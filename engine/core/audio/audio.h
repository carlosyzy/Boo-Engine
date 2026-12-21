#pragma once
#pragma once
#include <vector>
#include "core/private/platform.h"
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) || defined(BOO_PLATFORM_ANDROID)
#include "libs/include/miniaudio/miniaudio.h"
#elif defined(BOO_PLATFORM_HARMONYOS)
#include <ohaudio/native_audiostreambuilder.h>
#include <ohaudio/native_audiorenderer.h>
#endif
namespace Boo
{
        enum class EAudioState : int
        {
                None,
                Playing,
                Paused,
                Stopped,
        };
        class AudioAsset;
        class Audio
        {
        protected:
                long long _startTime;
                float _duration;
                float _time;
                float _volume;
                bool _loop;
                EAudioState _state;
                AudioAsset *_asset;
                bool _isReleased;
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) || defined(BOO_PLATFORM_ANDROID)
                ma_engine *_engine;
                ma_sound _sound;
                ma_audio_buffer _buffer;
                bool _miniaudioWriteData(AudioAsset *audioAsset);
#elif defined(BOO_PLATFORM_HARMONYOS)
                OH_AudioStreamBuilder *_builder;
                OH_AudioRenderer *_renderer;
                size_t _readOffset;
                static OH_AudioData_Callback_Result _OHAudioOnWriteData(OH_AudioRenderer *renderer, void *userData, void *audioData, int32_t audioDataSize);
                virtual bool _OHAudioWriteData(void *audioData, int32_t audioDataSize);
#endif
                
                void _play();
                void _pause();
                void _resume();
                void _stop();
        public:
                Audio();
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) || defined(BOO_PLATFORM_ANDROID)
                bool initMiniaudio(ma_engine *engine);
#elif defined(BOO_PLATFORM_HARMONYOS)
                bool initOHAudio();
#endif
                void setAudioAsset(AudioAsset *audioAsset);
                virtual void setVolume(float volume);
                float getDuration();
                float getLifetime();
                const EAudioState getState();
                bool isReleased();
                ~Audio();
        };
} // namespace Boo
