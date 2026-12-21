#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
extern "C"
{
#include "libavutil/avutil.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
#include "libswresample/swresample.h"
}
#include "core/asset/asset.h"
namespace Boo
{
	constexpr int AudioChannels = 2;
	constexpr int AudioSampleRate = 48000;
	constexpr AVSampleFormat AudioSampleFormat = AV_SAMPLE_FMT_FLT;

	class AssetManager;
	class AudioAsset : public Asset
	{
	private:
		/**
		 * @brief 音频原始数据缓冲区
		 */
		std::vector<uint8_t> _audioBuffer;
		/**
		 * @brief PCM 数据（浮点交错格式: L R L R ...)
		 */
		std::vector<float> _pcmData; // PCM 数据（浮点交错格式: L R L R ...）
		void _decodeAudio();

	public:
		AudioAsset(AssetManager *manager);
		AudioAsset(AssetManager *manager, std::string path, std::string name);
		void create(std::vector<uint8_t> &audioBuffer);
		const float &getDuration();
		const size_t &getTotalSamples();
		bool isValid();
		const std::vector<float>& getPCMData();

		void destroy() override;
		~AudioAsset() {};
	};

} // namespace Boo

// /**
//  * @brief 音频解码结果结构体
//  */
// struct AudioDecodeResult {

// 	int sampleRate = AudioSampleRate;          // 采样率
// 	int channels = AudioChannels;                // 声道数
// 	AVSampleFormat sampleFmt = AV_SAMPLE_FMT_FLT;

// 	bool isValid() const { return !pcmData.empty(); }
// };