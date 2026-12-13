#include "audio-music.h"
#include "core/asset/audio-asset.h"

namespace Boo
{
    AudioMusic::AudioMusic() : Audio()
    {
    }
#if defined(BOO_PLATFORM_HARMONYOS)
    bool AudioMusic::_OHAudioWriteData(void *audioData, int32_t audioDataSize)
    {
        if (this->_asset == nullptr || this->_state == EAudioState::Stopped)
        {
            std::memset(audioData, 0, audioDataSize);
            return false;
        }
        const std::vector<float>& pcmData = this->_asset->getPCMData();
        const size_t totalBytes = pcmData.size() * sizeof(float);
        uint8_t *dst = static_cast<uint8_t *>(audioData);
        size_t filled = 0;
        // 循环填充，直到填满系统请求的 audioDataSize 字节
        while (filled < static_cast<size_t>(audioDataSize))
        {
            // 偏移到达末尾：循环模式则回到开头，否则补静音并结束
            if (this->_readOffset >= totalBytes)
            {
                if (this->_loop)
                {
                    this->_readOffset = 0; // 重置偏移，实现循环
                    continue;
                }
                std::memset(dst + filled, 0, audioDataSize - filled);
                this->stop();
                break;
            }

            size_t remainBytes = totalBytes - this->_readOffset;
            size_t copyBytes = std::min(static_cast<size_t>(audioDataSize) - filled, remainBytes);
            const uint8_t *src = reinterpret_cast<const uint8_t *>(pcmData.data()) + this->_readOffset;
            std::memcpy(dst + filled, src, copyBytes);
            this->_readOffset += copyBytes;
            filled += copyBytes;
        }
        return true;
    }
#endif
    void AudioMusic::play(bool loop)
    {
        this->_isReleased = false;
        this->_loop = loop;
        this->_play();
    }
    void AudioMusic::stop()
    {
        this->_stop();
    }
    void AudioMusic::pause()
    {
        this->_pause();
    }
    void AudioMusic::resume()
    {
        this->_resume();
    }
    void AudioMusic::setVolume(float volume)
    {
        Audio::setVolume(volume);
    }
    void AudioMusic::destroy()
    {
        this->_isReleased = true;
    }
    AudioMusic::~AudioMusic()
    {
        
    }
} // namespace Boo