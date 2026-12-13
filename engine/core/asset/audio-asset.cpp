#include "audio-asset.h"
#include "log.h"
#include "core/asset/asset-manager.h"

namespace Boo
{
    AudioAsset::AudioAsset(AssetManager *manager) : Asset(manager)
    {
        this->_type = EAssetType::Audio;
    }
    AudioAsset::AudioAsset(AssetManager *manager, std::string path, std::string name) : Asset(manager, path, name)
    {
        this->_type = EAssetType::Audio;
    }
    void AudioAsset::create(std::vector<uint8_t> &audioBuffer)
    {
        this->_audioBuffer = audioBuffer;
        this->_decodeAudio();
    }
    void AudioAsset::_decodeAudio()
    {
        int ret = 0;

        // 1. 准备内存读取器
        struct MemoryBuffer
        {
            const uint8_t *data;
            size_t size;
            size_t pos; // 使用 size_t，避免溢出
        };
        MemoryBuffer mb = {this->_audioBuffer.data(), this->_audioBuffer.size(), 0};

        // 分配 AVIO 缓冲区
        const int AVIO_BUFFER_SIZE = 4096 * 4;
        unsigned char *avioBuffer = static_cast<unsigned char *>(av_malloc(AVIO_BUFFER_SIZE));
        if (!avioBuffer)
        {
            LOGE("[Boo:AudioAsset]::Failed to allocate AVIO buffer %s", this->_path.c_str());
            return;
        }

        // 创建 AVIOContext
        AVIOContext *avioCtx = avio_alloc_context(
            avioBuffer,
            AVIO_BUFFER_SIZE,
            0, // 只读
            &mb,
            [](void *opaque, uint8_t *buf, int bufSize) -> int
            {
                MemoryBuffer *m = static_cast<MemoryBuffer *>(opaque);
                int bytesToRead = std::min(bufSize, static_cast<int>(m->size - m->pos));
                if (bytesToRead == 0)
                {
                    return AVERROR_EOF;
                }
                memcpy(buf, m->data + m->pos, bytesToRead);
                m->pos += bytesToRead;
                return bytesToRead;
            },
            nullptr,
            [](void *opaque, int64_t offset, int whence) -> int64_t
            {
                MemoryBuffer *m = static_cast<MemoryBuffer *>(opaque);
                if (whence == AVSEEK_SIZE)
                {
                    return static_cast<int64_t>(m->size);
                }
                int64_t newPos = 0;
                if (whence == SEEK_SET)
                {
                    newPos = offset;
                }
                else if (whence == SEEK_CUR)
                {
                    newPos = static_cast<int64_t>(m->pos) + offset;
                }
                else if (whence == SEEK_END)
                {
                    newPos = static_cast<int64_t>(m->size) + offset;
                }
                m->pos = std::max<int64_t>(0, std::min<int64_t>(newPos, static_cast<int64_t>(m->size)));
                return static_cast<int64_t>(m->pos);
            });

        if (!avioCtx)
        {
            av_free(avioBuffer);
            LOGE("[Boo:AudioAsset]::Failed to create AVIOContext");
            return;
        }

        AVFormatContext *fmtCtx = avformat_alloc_context();
        fmtCtx->pb = avioCtx;
        ret = avformat_open_input(&fmtCtx, nullptr, nullptr, nullptr);
        if (ret < 0)
        {
            char errbuf[128];
            av_strerror(ret, errbuf, sizeof(errbuf));
            LOGE("[Boo:AudioAsset]::avformat_open_input failed: %s", errbuf);
            avio_context_free(&avioCtx);
            avformat_free_context(fmtCtx);
            return;
        }

        ret = avformat_find_stream_info(fmtCtx, nullptr);
        if (ret < 0)
        {
            char errbuf[128];
            av_strerror(ret, errbuf, sizeof(errbuf));
            LOGE("[Boo:AudioAsset]::avformat_find_stream_info failed: %s", errbuf);
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }

        // 3. 查找音频流
        int audioStreamIndex = -1;
        for (unsigned int i = 0; i < fmtCtx->nb_streams; ++i)
        {
            if (fmtCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO)
            {
                audioStreamIndex = i;
                break;
            }
        }

        if (audioStreamIndex == -1)
        {
            LOGE("[Boo:AudioAsset]::No audio stream found");
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }

        // 4. 初始化解码器
        AVCodecParameters *codecPar = fmtCtx->streams[audioStreamIndex]->codecpar;
        const AVCodec *codec = avcodec_find_decoder(codecPar->codec_id);
        if (!codec)
        {
            LOGE("[Boo:AudioAsset]::Decoder not found");
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }


        AVCodecContext *codecCtx = avcodec_alloc_context3(codec);
        avcodec_parameters_to_context(codecCtx, codecPar);


        ret = avcodec_open2(codecCtx, codec, nullptr);
        if (ret < 0)
        {
            char errbuf[128];
            av_strerror(ret, errbuf, sizeof(errbuf));
            LOGE("[Boo:AudioAsset]::avcodec_open2 failed: %s", errbuf);
            avcodec_free_context(&codecCtx);
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }


        // 5. 初始化重采样器（转为浮点交错格式）✅ 使用新版API
        // 输入声道布局：如果未设置，则使用默认布局
        AVChannelLayout inChannelLayout;
        if (codecCtx->ch_layout.nb_channels > 0)
        {
            // 直接使用解码器的声道布局
            ret = av_channel_layout_copy(&inChannelLayout, &codecCtx->ch_layout);
            if (ret < 0)
            {
                LOGE("[Boo:AudioAsset]::Failed to copy input channel layout");
                avcodec_free_context(&codecCtx);
                avformat_close_input(&fmtCtx);
                avio_context_free(&avioCtx);
                return;
            }
        }
        else
        {
            // 降级方案：使用默认布局
            av_channel_layout_default(&inChannelLayout, codecCtx->ch_layout.nb_channels);
        }


        // 输出声道布局：立体声
        AVChannelLayout outChannelLayout = AV_CHANNEL_LAYOUT_STEREO;


        // ✅ 使用 swr_alloc_set_opts2 一次性配置所有参数
        SwrContext *swrCtx = nullptr;
        ret = swr_alloc_set_opts2(&swrCtx,
                                  &outChannelLayout,     // 输出声道布局
                                  AV_SAMPLE_FMT_FLT,     // 输出采样格式（浮点）
                                  AudioSampleRate,       // 输出采样率
                                  &inChannelLayout,      // 输入声道布局
                                  codecCtx->sample_fmt,  // 输入采样格式
                                  codecCtx->sample_rate, // 输入采样率
                                  0,                     // 日志级别
                                  nullptr);              // 日志上下文
        if (ret < 0 || !swrCtx)
        {
            char errbuf[128];
            av_strerror(ret, errbuf, sizeof(errbuf));
            LOGE("[Boo:AudioAsset]::swr_alloc_alloc_set_opts2 failed: %s", errbuf);
            av_channel_layout_uninit(&inChannelLayout);
            avcodec_free_context(&codecCtx);
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }
        ret = swr_init(swrCtx);
        if (ret < 0)
        {
            char errbuf[128];
            av_strerror(ret, errbuf, sizeof(errbuf));
            LOGE("[Boo:AudioAsset]::swr_init failed: %s", errbuf);
            swr_free(&swrCtx);
            av_channel_layout_uninit(&inChannelLayout);
            avcodec_free_context(&codecCtx);
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }
        // // 保存音频参数
        // sampleRate = AudioSampleRate;
        // channels = AudioChannels; // 强制立体声
        // sampleFmt = AV_SAMPLE_FMT_FLT;

        // 6. 解码所有帧
        AVPacket *pkt = av_packet_alloc();
        AVFrame *frame = av_frame_alloc();
        std::vector<float> tempBuffer;

        if (!pkt || !frame)
        {
            LOGE("[Boo:AudioAsset]::Failed to allocate packet/frame");
            av_packet_free(&pkt);
            av_frame_free(&frame);
            swr_free(&swrCtx);
            av_channel_layout_uninit(&inChannelLayout);
            avcodec_free_context(&codecCtx);
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }


        // 预分配输出缓冲区（最大采样数）
        int maxOutSamples = 4096; // 根据实际帧大小动态调整
        uint8_t **outData = nullptr;
        int outLinesize = 0;
        ret = av_samples_alloc_array_and_samples(&outData, &outLinesize,
                                                 outChannelLayout.nb_channels,
                                                 maxOutSamples,
                                                 AV_SAMPLE_FMT_FLT, 0);
        if (ret < 0)
        {
            LOGE("[Boo:AudioAsset]::Failed to allocate output buffer");
            av_packet_free(&pkt);
            av_frame_free(&frame);
            swr_free(&swrCtx);
            av_channel_layout_uninit(&inChannelLayout);
            avcodec_free_context(&codecCtx);
            avformat_close_input(&fmtCtx);
            avio_context_free(&avioCtx);
            return;
        }

        int sentOk = 0, sendFail = 0, frames = 0, converted = 0;
        while (av_read_frame(fmtCtx, pkt) >= 0)
        {
            if (pkt->stream_index == audioStreamIndex)
            {
                ret = avcodec_send_packet(codecCtx, pkt);
                if (ret < 0)
                {
                    // ← 原来这里什么都不打
                    if (sendFail < 3)
                    {
                        char eb[128];
                        av_strerror(ret, eb, sizeof(eb));
                        LOGE("[Boo:AudioAsset]::send_packet failed: %s", eb);
                    }
                    ++sendFail;
                    av_packet_unref(pkt);
                    continue;
                }
                ++sentOk;
                while (ret >= 0)
                {
                    ret = avcodec_receive_frame(codecCtx, frame);
                    if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
                        break;
                    if (ret < 0)
                    {
                        LOGE("[Boo:AudioAsset]::avcodec_receive_frame error");
                        break;
                    }
                    ++frames;
                    int convertedSamples = swr_convert(
                        swrCtx, outData, maxOutSamples,
                        const_cast<const uint8_t **>(frame->data),
                        frame->nb_samples);
                    // ← swr_convert 返回负数原来也是静默的
                    if (convertedSamples < 0 && converted == 0)
                    {
                        char eb[128];
                        av_strerror(convertedSamples, eb, sizeof(eb));
                        LOGE("[Boo:AudioAsset]::swr_convert failed: %s", eb);
                    }
                    if (convertedSamples > 0)
                    {
                        converted += convertedSamples;
                        float *floatData = reinterpret_cast<float *>(outData[0]);
                        size_t currentSize = tempBuffer.size();
                        tempBuffer.resize(currentSize + convertedSamples * AudioChannels);
                        memcpy(tempBuffer.data() + currentSize, floatData,
                               convertedSamples * AudioChannels * sizeof(float));
                    }
                    av_frame_unref(frame);
                }
            }
            av_packet_unref(pkt);
        }

        // 刷新解码器
        avcodec_send_packet(codecCtx, nullptr);
        while (avcodec_receive_frame(codecCtx, frame) == 0)
        {
            // const uint8_t** inData = frame->data;
            const int convertedSamples = swr_convert(
                swrCtx,
                outData,
                maxOutSamples,
                const_cast<const uint8_t **>(frame->data), // 直接传递，加 const_cast
                frame->nb_samples);
            if (convertedSamples > 0)
            {
                float *floatData = reinterpret_cast<float *>(outData[0]);
                size_t currentSize = tempBuffer.size();
                tempBuffer.resize(currentSize + convertedSamples * AudioChannels);
                memcpy(tempBuffer.data() + currentSize, floatData,
                       convertedSamples * AudioChannels * sizeof(float));
            }
            av_frame_unref(frame);
        }

        // 解码器已排空，取出重采样器中缓存的剩余 PCM。
        for (;;)
        {
            ret = swr_convert(swrCtx, outData, maxOutSamples, nullptr, 0);

            if (ret == 0)
            {
                break;
            }
            if (ret < 0)
            {
                char errbuf[128];
                av_strerror(ret, errbuf, sizeof(errbuf));
                LOGE("[Boo:AudioAsset]::swr_convert flush failed: %s", errbuf);
                tempBuffer.clear();
                break;
            }

            // ret 是每声道的帧数，输出缓冲是交错 Float32。
            const auto *samples = reinterpret_cast<const float *>(outData[0]);
            const auto sampleCount = static_cast<size_t>(ret) * AudioChannels;
            tempBuffer.insert(tempBuffer.end(), samples, samples + sampleCount);
        }
        // 7. 移动到结果
        this->_pcmData = std::move(tempBuffer);
        LOGI("[Boo:AudioAsset]::sampleRate:%d", AudioSampleRate);
        LOGI("[Boo:AudioAsset]::channels:%d", AudioChannels);
        // 8. 清理
        av_freep(&outData[0]); // 释放输出缓冲区
        av_freep(&outData);
        av_packet_free(&pkt);
        av_frame_free(&frame);
        swr_free(&swrCtx);
        av_channel_layout_uninit(&inChannelLayout); // ✅ 必须清理
        avcodec_free_context(&codecCtx);
        avformat_close_input(&fmtCtx);
        avio_context_free(&avioCtx);
    }
    const float &AudioAsset::getDuration()
    {
        return static_cast<float>(this->_pcmData.size() / AudioChannels) / AudioSampleRate;
    }
    const size_t &AudioAsset::getTotalSamples()
    {
        return this->_pcmData.size() / AudioChannels;
    }
    bool AudioAsset::isValid()
    {
        return !this->_pcmData.empty();
    }
    const std::vector<float>& AudioAsset::getPCMData()
    {
        return this->_pcmData;
    }

    void AudioAsset::destroy()
    {
    }
}
