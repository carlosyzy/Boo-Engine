#pragma once
#include <string>
#include <vector>
#include "core/audio/audio.h"
namespace Boo
{
    class AudioMusic;
    class AudioSound;
    class AudioAsset;
    class AudioManager
    {
    private:
        static constexpr int MAX_MUSIC_INSTANCES = 10;
        static constexpr int MAX_SOUND_INSTANCES = 20;
        

        float _volume;
        bool _initialized;
        std::vector<AudioSound *> _sounds;
        std::vector<AudioMusic *> _musics;
        void _init();
        void _initminiaudio();
        AudioMusic *_playMusic(AudioAsset *audioAsset, bool loop);
        void _playSound(AudioAsset *audioAsset);


    private:
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) || defined(BOO_PLATFORM_ANDROID)
        ma_engine _engine;
        ma_device _device;
        void static _ma_data_callback(ma_device *pDevice, void *pOutput, const void *pInput, ma_uint32 frameCount);
#elif defined(BOO_PLATFORM_HARMONYOS)

#endif
    public:
        AudioManager();
        ~AudioManager();

        /**
         * @brief 播放音乐
         * @param audioPath 音乐路径
         * @return Audio对象
         * 播放完毕后不会自动销毁，需要手动调用destroy方法
         */
        AudioMusic *playMusic(std::string audioPath, bool loop);
        /**
         * @brief 播放音乐
         *
         * @param audioAsset 音乐资产
         * @return Audio对象
         */
        AudioMusic *playMusic(AudioAsset *audioAsset, bool loop);
        /**
         * @brief 播放音效
         *
         * @param audioPath 音效路径
         */
        void playSound(std::string audioPath);
        /**
         * @brief 播放音效
         *
         * @param audioAsset 音效资产
         */
        void playSound(AudioAsset *audioAsset);
        void setVolume(float volume);
        float getVolume();
        void update(float dt);
        void destroy();
    };
}