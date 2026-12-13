#include "audio-sound.h"
#include "core/asset/audio-asset.h"
namespace Boo
{
    AudioSound::AudioSound() : Audio()
    {
    }
#if defined(BOO_PLATFORM_HARMONYOS)
    bool AudioSound::_OHAudioWriteData(void *audioData, int32_t audioDataSize)
    {
        if (this->_asset == nullptr || this->_state == EAudioState::Stopped)
        {
            std::memset(audioData, 0, audioDataSize);
            return false;
        }
        const std::vector<float>& pcmData = this->_asset->getPCMData();
        size_t totalBytes = pcmData.size() * sizeof(float);
        if(this->_readOffset >= totalBytes){
            this->_readOffset = 0;
            std::memset(audioData, 0, audioDataSize);
            this->stop();
            return false;
        }
        size_t remainBytes = totalBytes - this->_readOffset;
        size_t copyBytes = std::min(static_cast<size_t>(audioDataSize), remainBytes);
        // 从vector中拷贝数据到系统缓冲区
        const uint8_t *src = reinterpret_cast<const uint8_t *>(pcmData.data()) + this->_readOffset;
        std::memcpy(audioData, src, copyBytes);
        this->_readOffset += copyBytes;
        // 剩余数据不足时，补齐静音并标记播放完成
        if (copyBytes < static_cast<size_t>(audioDataSize)) {
            std::memset(static_cast<uint8_t *>(audioData) + copyBytes, 0, audioDataSize - copyBytes);
        }
        return true;
    }
#endif
    void AudioSound::play()
    {
        this->_isReleased = false;
        this->_play();
    }
    void AudioSound::stop()
    {
        this->_stop();
        this->_isReleased = true;
    }
    void AudioSound::setVolume(float volume)
    {
        Audio::setVolume(volume);
    }
    AudioSound::~AudioSound()
    {
        
    }
} // namespace Boo