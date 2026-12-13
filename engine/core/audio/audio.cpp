#include "audio-sound.h"
#include "log.h"
#include "core/asset/audio-asset.h"
#include "core/util/time-util.h"
namespace Boo
{
	Audio::Audio() : _asset(nullptr),
		_duration(0.0f),
		_time(0.0f),
		_volume(0.5f),
		_loop(false),
		_state(EAudioState::None)
	{
	}

#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) || defined(BOO_PLATFORM_ANDROID)
	bool Audio::initMiniaudio(ma_engine* engine)
	{
		this->_engine = engine;
		return true;
	}
	bool Audio::_miniaudioWriteData(AudioAsset *audioAsset)
	{
		// AudioSampleRate 采8000Hz
		const ma_uint64 frameCount = static_cast<ma_uint64>(audioAsset->getPCMData().size() / static_cast<size_t>(AudioChannels));
		ma_audio_buffer_config bufferConfig = ma_audio_buffer_config_init(
			ma_format_f32, // 对应 AV_SAMPLE_FMT_FLT
			static_cast<ma_uint32>(AudioChannels), 
			frameCount,
			audioAsset->getPCMData().data(), // 只引用，不拷贝
			nullptr);
		bufferConfig.sampleRate = static_cast<ma_uint32>(AudioSampleRate);
		ma_result ret = ma_audio_buffer_init(&bufferConfig, &this->_buffer);
		if (ret != MA_SUCCESS)
		{
			LOGE("[Boo:AudioSound]::init: ma_audio_buffer_init failed: %d", ret);
			return false;
		}
		ret = ma_sound_init_from_data_source(
			this->_engine,
			&this->_buffer,
			MA_SOUND_FLAG_NO_SPATIALIZATION | MA_SOUND_FLAG_NO_PITCH,
			nullptr,
			&this->_sound
		);
		if (ret != MA_SUCCESS)
		{
			LOGE("[Boo:AudioSound]::init: ma_sound_init_from_data_source failed: %d", ret);
			ma_audio_buffer_uninit(&this->_buffer);
			return false;
		}
		ma_sound_set_volume(&this->_sound, this->_volume);
		return true;
	}
#elif defined(BOO_PLATFORM_HARMONYOS)
	bool Audio::initOHAudio()
	{
		OH_AudioStream_Result result = OH_AudioStreamBuilder_Create(&this->_builder, AUDIOSTREAM_TYPE_RENDERER);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_Create failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		// 设置音频采样率
		// 从API版本26.0.0开始：音频渲染扩展支持8000Hz到384000Hz范围内以10Hz为步长的采样率值。具体设备支持的采样率规格会存在差异。
		result = OH_AudioStreamBuilder_SetSamplingRate(this->_builder, AudioSampleRate);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_SetSamplingRate failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		// 设置音频声道。
		result = OH_AudioStreamBuilder_SetChannelCount(this->_builder, AudioChannels);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_SetChannelCount failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		// 设置音频采样格式。
		result = OH_AudioStreamBuilder_SetSampleFormat(this->_builder, AUDIOSTREAM_SAMPLE_F32LE);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_SetSampleFormat failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		// 设置音频流的编码类型。
		result = OH_AudioStreamBuilder_SetEncodingType(this->_builder, AUDIOSTREAM_ENCODING_TYPE_RAW);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_SetEncodingType failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		// 设置输出音频流的工作场景。
		result = OH_AudioStreamBuilder_SetRendererInfo(this->_builder, AUDIOSTREAM_USAGE_MUSIC);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_SetRendererInfo failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		// 设置音频流的低延迟模式。
		result = OH_AudioStreamBuilder_SetLatencyMode(this->_builder, AUDIOSTREAM_LATENCY_MODE_FAST);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_SetLatencyMode failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		// 设置写入数据回调（API 12 起支持）
		result = OH_AudioStreamBuilder_SetRendererWriteDataCallback(this->_builder, _OHAudioOnWriteData, this);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_SetRendererWriteDataCallback failed, result: %d", result);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		result = OH_AudioStreamBuilder_GenerateRenderer(this->_builder, &this->_renderer);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGW("[Boo:Audio]::OH_AudioStreamBuilder_GenerateRenderer failed, result: %d", result);
			OH_AudioRenderer_Flush(this->_renderer);
			OH_AudioRenderer_Release(this->_renderer);
			OH_AudioStreamBuilder_Destroy(this->_builder);
			return false;
		}
		return true;
	}
	OH_AudioData_Callback_Result Audio::_OHAudioOnWriteData(OH_AudioRenderer* renderer, void* userData, void* audioData, int32_t audioDataSize)
	{
		Audio* audio = static_cast<Audio*>(userData);
		if (audio == nullptr)
		{
			std::memset(audioData, 0, audioDataSize);
			return AUDIO_DATA_CALLBACK_RESULT_INVALID;
		}
		bool success = audio->_OHAudioWriteData(audioData, audioDataSize);
		if (!success)
		{
			return AUDIO_DATA_CALLBACK_RESULT_INVALID;
		}
		return AUDIO_DATA_CALLBACK_RESULT_VALID;
	}
	bool Audio::_OHAudioWriteData(void* audioData, int32_t audioDataSize)
	{
		std::memset(audioData, 0, audioDataSize);
		return false;
	}
#endif
	void Audio::setAudioAsset(AudioAsset* audioAsset)
	{
		if (this->_state == EAudioState::Playing)
		{
			this->_stop();
		}
		this->_asset = audioAsset;
		if (this->_asset == nullptr)
		{
			LOGE("[Boo:AudioSound]::Failed to initialize audio: audio _asset is null");
			return;
		}
		this->_time = 0.0f;
		this->_startTime = TimeUtil::nowTime();
		this->_duration = this->_asset->getDuration();
		if (!this->_asset->isValid())
		{
			LOGE("[Boo:AudioSound]::init: invalid PCM data");
			return;
		}
#if defined(BOO_PLATFORM_HARMONYOS)
		this->_readOffset = 0;
#else
		bool success = this->_miniaudioWriteData(this->_asset);
		if (!success)
		{
			LOGE("[Boo:AudioSound]::init: failed to write audio data");
			return;
		}
#endif
		this->_state = EAudioState::Stopped;
	}

	void Audio::_play()
	{
		if (this->_state != EAudioState::Stopped)
		{
			return;
		}
		this->_time = 0;
		this->_state = EAudioState::Playing;
#if defined(BOO_PLATFORM_HARMONYOS)
		this->_readOffset = 0;
		OH_AudioStream_Result result = OH_AudioRenderer_Start(this->_renderer);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGE("[Boo:AudioSound]::play: OH_AudioRenderer_Start failed: %d", result);
			return;
		}
#else
		ma_sound_seek_to_second(&this->_sound, 0);
        ma_sound_set_looping(&this->_sound, this->_loop?MA_TRUE:MA_FALSE); // 启用循环
		ma_sound_start(&this->_sound);
#endif
	}
	void Audio::_pause()
	{
		if (this->_state != EAudioState::Playing)
		{
			return;
		}
		this->_state = EAudioState::Paused;
#if defined(BOO_PLATFORM_HARMONYOS)
		OH_AudioStream_Result result = OH_AudioRenderer_Pause(this->_renderer);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGE("[Boo:Audio]::pause: OH_AudioRenderer_Pause failed: %d", result);
			return;
		}
#else
		ma_sound_get_cursor_in_seconds(&this->_sound, &this->_time); //_time
		ma_sound_stop(&this->_sound);
#endif
	}
	void Audio::_resume()
	{
		if (this->_state != EAudioState::Paused)
		{
			return;
		}
		this->_state = EAudioState::Playing;
#if defined(BOO_PLATFORM_HARMONYOS)
		OH_AudioStream_Result result = OH_AudioRenderer_Start(this->_renderer);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGE("[Boo:AudioMusic]::play: OH_AudioRenderer_Start failed: %d", result);
			return;
		}
#else
		ma_sound_seek_to_second(&this->_sound, this->_time);
		ma_sound_start(&this->_sound);
#endif
	}
	void Audio::_stop()
	{
		if (this->_state == EAudioState::Stopped)
		{
			return;
		}
		this->_time = 0;
		this->_duration = 0.0;
		this->_asset = nullptr;
		this->_state = EAudioState::Stopped;
#if defined(BOO_PLATFORM_HARMONYOS)
		this->_readOffset = 0;
		OH_AudioStream_Result result = OH_AudioRenderer_Stop(this->_renderer);
		if (result != AUDIOSTREAM_SUCCESS)
		{
			LOGE("[Boo:AudioSound]::stop: OH_AudioRenderer_Stop failed: %d", result);
		}
#else
		ma_sound_stop(&this->_sound);
		ma_sound_seek_to_second(&this->_sound, 0); // ✅ 关键：重置到开头
		ma_sound_uninit(&this->_sound);
		ma_audio_buffer_uninit(&this->_buffer);
#endif
	}
	void Audio::setVolume(float volume)
	{
		if (this->_volume == volume)
		{
			return;
		}
		this->_volume = std::clamp(volume, 0.0f, 1.0f);
		if (this->_state != EAudioState::Playing)
		{
			return;
		}
#if defined(BOO_PLATFORM_HARMONYOS)
		OH_AudioRenderer_SetVolume(this->_renderer, this->_volume);
#else
		ma_sound_set_volume(&this->_sound, this->_volume);
#endif
	}
	float Audio::getDuration()
	{
		return this->_duration;
	}
	float Audio::getLifetime()
	{
		return static_cast<float>(TimeUtil::nowTime() - this->_startTime) / 1000.0f;
	}
	bool Audio::isReleased()
	{
		return this->_isReleased;
	}
	const EAudioState Audio::getState()
	{
		return this->_state;
	}
	Audio::~Audio()
	{
	}

	// #if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) ||                     \
//     defined(BOO_PLATFORM_ANDROID)
	// AudioSound::AudioSound(ma_engine *engine)
	//     : _asset(nullptr), _duration(0.0f), _time(0.0f), _volume(0.5f), _startTime(0.0f), _state(EAudioState::None) {
	//     this->_engine = engine;
	// }
	// #elif defined(BOO_PLATFORM_HARMONYOS)
	// AudioSound::AudioSound() : _asset(nullptr), _duration(0.0f), _time(0.0f), _volume(0.5f), _state(EAudioState::None) {}
	// OH_AudioData_Callback_Result AudioSound::_OHAudioOnWriteData(OH_AudioRenderer *renderer, void *userData,
	//                                                              void *audioData, int32_t audioDataSize) {
	//     AudioSound *audio = static_cast<AudioSound *>(userData);
	//     if (audio == nullptr || audio->_asset == nullptr || audio->_state == EAudioState::Stopped) {
	//         std::memset(audioData, 0, audioDataSize);
	//         return AUDIO_DATA_CALLBACK_RESULT_VALID;
	//     }
	//     const auto &result = audio->_asset->getPCMData();
	//     size_t totalBytes = result.pcmData.size() * sizeof(float);
	//     size_t remainBytes = totalBytes - audio->_readOffset;
	//     size_t copyBytes = std::min(static_cast<size_t>(audioDataSize), remainBytes);
	//     // 从vector中拷贝数据到系统缓冲区
	//     const uint8_t *src = reinterpret_cast<const uint8_t *>(result.pcmData.data()) + audio->_readOffset;
	//     std::memcpy(audioData, src, copyBytes);
	//     audio->_readOffset += copyBytes;
	//     // 剩余数据不足时，补齐静音并标记播放完成
	//     if (copyBytes < static_cast<size_t>(audioDataSize)) {
	//         std::memset(static_cast<uint8_t *>(audioData) + copyBytes, 0, audioDataSize - copyBytes);
	//         audio->_state = EAudioState::Stopped;
	//     }
	//     return AUDIO_DATA_CALLBACK_RESULT_VALID;
	// }
	// #endif
	// void AudioSound::init(AudioAsset *audioAsset, float volume) {
	//     this->_state = EAudioState::Invalid;
	//     if (audioAsset == nullptr) {
	//         LOGE("[Boo:AudioSound]::Failed to initialize audio: audio _asset is null");
	//         return;
	//     }
	//     this->_time = 0.0f;
	//     this->_volume = std::clamp(volume, 0.0f, 1.0f);
	//     this->_asset = audioAsset;
	//     this->_duration = audioAsset->getDuration();
	//     this->_startTime = TimeUtil::nowTime();

	//     const auto &result = this->_asset->getPCMData();
	//     if (!result.isValid() || result.channels <= 0 || result.sampleRate <= 0) {
	//         LOGE("[Boo:AudioSound]::init: invalid PCM data");
	//         return;
	//     }
	// #if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) ||defined(BOO_PLATFORM_ANDROID)
	//     // pcmData 是交错的，帧数 = 采样点总数 / 声道数
	//     const ma_uint64 frameCount = static_cast<ma_uint64>(result.pcmData.size() / static_cast<size_t>(result.channels));
	//     ma_audio_buffer_config bufferConfig =
	//         ma_audio_buffer_config_init(ma_format_f32, // 对应 AV_SAMPLE_FMT_FLT
	//                                     static_cast<ma_uint32>(result.channels), frameCount,
	//                                     result.pcmData.data(), // 只引用，不拷贝
	//                                     nullptr);
	//     bufferConfig.sampleRate = static_cast<ma_uint32>(result.sampleRate);
	//     ma_result ret = ma_audio_buffer_init(&bufferConfig, &this->_buffer);
	//     if (ret != MA_SUCCESS) {
	//         LOGE("[Boo:AudioSound]::init: ma_audio_buffer_init failed: %d", ret);
	//         return;
	//     }
	//     ret = ma_sound_init_from_data_source(this->_engine, &this->_buffer,
	//                                          MA_SOUND_FLAG_NO_SPATIALIZATION | MA_SOUND_FLAG_NO_PITCH, nullptr,
	//                                          &this->_sound);
	//     if (ret != MA_SUCCESS) {
	//         LOGE("[Boo:AudioSound]::init: ma_sound_init_from_data_source failed: %d", ret);
	//         ma_audio_buffer_uninit(&this->_buffer);
	//         return;
	//     }
	//     ma_sound_set_volume(&this->_sound, this->_volume);
	// #elif defined(BOO_PLATFORM_HARMONYOS)
	//     this->_readOffset = 0;
	//     if (this->_state == EAudioState::Invalid) {
	//         OH_AudioRenderer_Flush(this->_renderer);
	//         OH_AudioRenderer_Release(this->_renderer);
	//         OH_AudioStreamBuilder_Destroy(this->_builder);
	//         this->_builder = nullptr;
	//         this->_renderer = nullptr;
	//     }
	//     OH_AudioStreamBuilder_Create(&this->_builder, AUDIOSTREAM_TYPE_RENDERER);
	//     // 设置音频采样率。
	//     // 从API版本26.0.0开始：音频渲染扩展支持8000Hz到384000Hz范围内以10Hz为步长的采样率值。具体设备支持的采样率规格会存在差异。
	//     OH_AudioStreamBuilder_SetSamplingRate(this->_builder, AudioSampleRate);
	//     // 设置音频声道。
	//     OH_AudioStreamBuilder_SetChannelCount(this->_builder, AudioChannels);
	//     // 设置音频采样格式。
	//     OH_AudioStreamBuilder_SetSampleFormat(this->_builder, AUDIOSTREAM_SAMPLE_F32LE);
	//     // 设置音频流的编码类型。
	//     OH_AudioStreamBuilder_SetEncodingType(this->_builder, AUDIOSTREAM_ENCODING_TYPE_RAW);
	//     // 设置输出音频流的工作场景。
	//     OH_AudioStreamBuilder_SetRendererInfo(this->_builder, AUDIOSTREAM_USAGE_MUSIC);
	//     // 设置音频流的低延迟模式。
	//     OH_AudioStreamBuilder_SetLatencyMode(this->_builder, AUDIOSTREAM_LATENCY_MODE_FAST);
	//     // 设置写入数据回调（API 12 起支持）
	//     OH_AudioStreamBuilder_SetRendererWriteDataCallback(this->_builder, _OHAudioOnWriteData, this);
	//     OH_AudioStreamBuilder_GenerateRenderer(this->_builder, &this->_renderer);
	//     if (this->_builder == nullptr || this->_renderer == nullptr) {
	//         return;
	//     }
	// #endif
	//     this->_state = EAudioState::Initialized;
	// }

	// f
	// void AudioSound::destroy() {
	//     // this->stop();
	//     // OH_AudioRenderer_Flush(this->_renderer);
	//     // OH_AudioRenderer_Release(this->_renderer);
	//     // OH_AudioStreamBuilder_Destroy(this->_builder);
	//     // this->_builder = nullptr;
	//     // this->_renderer = nullptr;
	// }
	// AudioSound::~AudioSound() {}
} // namespace Boo