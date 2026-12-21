#pragma once
#include "core/audio/audio.h"
namespace Boo
{
        class AudioAsset;
        class AudioSound : public Audio
        {
        protected:
#if defined(BOO_PLATFORM_HARMONYOS)
                bool _OHAudioWriteData(void *audioData, int32_t audioDataSize) override;
#endif
        public:
                AudioSound();
                void setVolume(float volume) override;
                void play();
                void stop();
                 ~AudioSound();
        };
} // namespace Boo