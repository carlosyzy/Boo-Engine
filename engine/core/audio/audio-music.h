#pragma once
#include "core/audio/audio.h"
namespace Boo
{
    class AudioAsset;
    class AudioMusic : public Audio
    {
    protected:
#if defined(BOO_PLATFORM_HARMONYOS)
        bool _OHAudioWriteData(void *audioData, int32_t audioDataSize) override;
#endif
    public:
        AudioMusic();
        ~AudioMusic();
        /**
         * 是否已释放
         * 内部使用，外部不建议直接访问
         */
        void play(bool loop = false);
        void setVolume(float volume) override;
        void stop();
        void pause();
        void resume();
        void destroy();
    };
} // namespace Boo