#include "audio-manager.h"
#include "boo.h"
#include "log.h"
#include "core/asset/asset-manager.h"
#include "core/asset/audio-asset.h"
#include "core/audio/audio-music.h"
#include "core/audio/audio-sound.h"
#include "core/util/time-util.h"

namespace Boo
{
    AudioManager::AudioManager():_initialized(false)
    {
        this->_init();
    }
    void AudioManager::_init()
    {
        if (this->_initialized)
        {
            return;
        }
        this->_initialized = true;
        this->_volume = 1.0f;
        // 预制10个音乐实例和20个音效实例
        this->_musics = {};
        this->_sounds = {};
        this->_initminiaudio();
    }
    void AudioManager::_initminiaudio()
    {
#if defined(BOO_PLATFORM_HARMONYOS)
        // HarmonyOS平台不支持miniaudio 使用自带的音频引擎OHAudio
        return;
#else
        ma_engine_config _config = ma_engine_config_init();
        _config.noDevice = MA_TRUE;
        _config.channels = AudioChannels;
        _config.sampleRate = AudioSampleRate;
        if (ma_engine_init(&_config, &this->_engine) != MA_SUCCESS)
        {
            LOGE("[Boo:AudioManager]::Failed to initialize audio engine");
            return;
        }

        ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
        deviceConfig.playback.format = ma_format_f32;   // 必须
        deviceConfig.playback.channels = AudioChannels; // 与引擎一致
        deviceConfig.sampleRate = AudioSampleRate;      // 与引擎一致
        deviceConfig.dataCallback = this->_ma_data_callback;
        deviceConfig.pUserData = &this->_engine; // 回调里靠它取引擎指针
        // Android 低延迟配置
        deviceConfig.performanceProfile = ma_performance_profile_low_latency;
        deviceConfig.aaudio.usage = ma_aaudio_usage_game;
        deviceConfig.periods = 1; // 激进；若卡顿改为 2
        if (ma_device_init(NULL, &deviceConfig, &this->_device) != MA_SUCCESS)
        {
            // 处理错误
            LOGE("[Boo:AudioManager]::Failed to initialize audio device");
            return;
        }
        ma_device_start(&this->_device);
#endif
    }
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) || defined(BOO_PLATFORM_ANDROID)
    // miniaudio 数据回调函数
    void AudioManager::_ma_data_callback(ma_device *pDevice, void *pOutput, const void *pInput, ma_uint32 frameCount)
    {
        ma_engine *pEngine = (ma_engine *)pDevice->pUserData;
        ma_engine_read_pcm_frames(pEngine, pOutput, frameCount, NULL);
        (void)pInput;
    }
#endif

    AudioMusic *AudioManager::playMusic(std::string audioPath, bool loop)
    {
        Asset *asset = assetManager->getAsset(audioPath, true);
        AudioAsset *audioAsset = dynamic_cast<AudioAsset *>(asset);
        return this->playMusic(audioAsset, loop);
    }
    AudioMusic *AudioManager::playMusic(AudioAsset *audioAsset, bool loop)
    {
        if (audioAsset == nullptr)
        {
            LOGE("[Boo:AudioManager]::Cannot play music: audio asset is null");
            return nullptr;
        }
        return this->_playMusic(audioAsset, loop);
    }
    AudioMusic *AudioManager::_playMusic(AudioAsset *audioAsset, bool loop)
    {
        if (audioAsset == nullptr)
        {
            LOGE("[Boo:AudioManager]::Cannot play music: audio asset is null");
            return nullptr;
        }
        AudioMusic *audio = nullptr;
        // 找一个已经停止的音乐实例
        for (int i = 0; i < this->_musics.size(); i++)
        {
            AudioMusic *music = this->_musics[i];
            if (music->isReleased())
            {
                audio = music;
                break;
            }
        }
        if (audio == nullptr)
        {
            if (this->_musics.size() < MAX_MUSIC_INSTANCES)
            {
                // 创建一个新的音乐实例
#if defined(BOO_PLATFORM_HARMONYOS)
                audio = new AudioMusic();
                bool success = audio->initOHAudio();
                if (!success)
                {
                    LOGE("[Boo:AudioManager]::Failed to initialize OHAudio");
                    delete audio;
                    audio = nullptr;
                }
                else
                {
                    this->_musics.push_back(audio);
                }
#else
                if (ma_device_get_state(&_device) != ma_device_state_uninitialized)
                {
                    // 设备尚未初始化成功，或处于无效状态
                    audio = new AudioMusic();
                    audio->initMiniaudio(&this->_engine);
                    this->_musics.push_back(audio);
                }
                else
                {
                    LOGW("[Boo:AudioManager]::Miniaudio device is not initialized");
                }
#endif
            }
        }
        if (audio == nullptr)
        {
            LOGE("[Boo:AudioManager]::No available music instance");
            return nullptr;
        }
        audio->setAudioAsset(audioAsset);
        audio->setVolume(this->_volume);
        audio->play(loop);
        return audio;
    }

    void AudioManager::playSound(std::string audioPath)
    {
        Asset *asset = assetManager->getAsset(audioPath, true);
        AudioAsset *audioAsset = dynamic_cast<AudioAsset *>(asset);
        this->playSound(audioAsset);
    }
    void AudioManager::playSound(AudioAsset *audioAsset)
    {
        if (audioAsset == nullptr)
        {
            LOGE("[Boo:AudioManager]::Cannot play sound: audio asset is null");
            return;
        }
        this->_playSound(audioAsset);
    }
    void AudioManager::_playSound(AudioAsset *audioAsset)
    {
        if (audioAsset == nullptr)
        {
            LOGE("[Boo:AudioManager]::Cannot play audio: audio asset is null");
            return;
        }
        // type:Music 优先级最高,不会被抵消;销毁方式只有两种:stop()或者非循环模式播放完毕后自动销毁
        AudioSound *audio = nullptr;
        for (int i = 0; i < this->_sounds.size(); i++)
        {
            AudioSound *sound = this->_sounds[i];
            if (sound->isReleased())
            {
                audio = sound;
                break;
            }
        }
        if (audio == nullptr)
        {
            if (this->_sounds.size() < MAX_SOUND_INSTANCES)
            {
                // 创建一个新的声音实例
#if defined(BOO_PLATFORM_HARMONYOS)
                audio = new AudioSound();
                bool success = audio->initOHAudio();
                if (!success)
                {
                    LOGE("[Boo:AudioManager]::Failed to initialize OHAudio");
                    delete audio;
                    audio = nullptr;
                }
                else
                {
                    this->_sounds.push_back(audio);
                }
#else
                if (ma_device_get_state(&_device) != ma_device_state_uninitialized)
                {
                    // 设备尚未初始化成功，或处于无效状态
                    audio = new AudioSound();
                    audio->initMiniaudio(&this->_engine);
                    this->_sounds.push_back(audio);
                }
                else
                {
                    LOGW("[Boo:AudioManager]::Miniaudio device is not initialized");
                }
#endif
            }
            else
            {
                AudioSound *oldest = nullptr;
                // 找一个已经停止的声音实例
                for (int i = 0; i < this->_sounds.size(); i++)
                {
                    AudioSound *sound = this->_sounds[i];
                    if (oldest == nullptr || sound->getLifetime() > oldest->getLifetime())
                    {
                        oldest = sound;
                    }
                }
                if (oldest != nullptr)
                {
                    audio = oldest;
                    audio->stop();
                }
            }
        }
        if (audio == nullptr)
        {
            LOGE("[Boo:AudioManager]::No available sound instance");
            return;
        }
        audio->setAudioAsset(audioAsset);
        audio->setVolume(this->_volume);
        audio->play();
    }

    void AudioManager::update(float dt)
    {
    }
    void AudioManager::setVolume(float volume)
    {
        if (volume < 0.0f)
        {
            volume = 0.0f;
        }
        else if (volume > 1.0f)
        {
            volume = 1.0f;
        }
        if (this->_volume == volume)
        {
            return;
        }
        this->_volume = volume;
        for (int i = 0; i < this->_sounds.size(); i++)
        {
            if (this->_sounds[i] != nullptr)
            {
                this->_sounds[i]->setVolume(volume);
            }
        }
        for (int i = 0; i < this->_musics.size(); i++)
        {
            if (this->_musics[i] != nullptr)
            {
                this->_musics[i]->setVolume(volume);
            }
        }
    }
    float AudioManager::getVolume() { return this->_volume; }
    void AudioManager::destroy() {}
    AudioManager::~AudioManager() {}
}