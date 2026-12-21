# audio-asset.h

[engine/core/asset/audio-asset.h](../../../../engine/core/asset/audio-asset.h)

`AudioAsset` 由 `.mp3` 文件加载得到，可在加载后交给 `AudioManager::playMusic` / `playSound` 播放，见 [Audio](../../audio/SKILL.md)。

```cpp
AudioAsset(AssetManager *manager);
AudioAsset(AssetManager *manager, std::string path, std::string name);
void create(std::vector<uint8_t> &audioBuffer);
const float &getDuration();
const size_t &getTotalSamples();
bool isValid();
const std::vector<float>& getPCMData();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void _decodeAudio();
```
