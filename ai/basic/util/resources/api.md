# Util API

以下声明摘自 `engine/core/util` 下的源码；所有方法均为静态方法。

## local-util.h

[engine/core/util/local-util.h](../../../../engine/core/util/local-util.h)

```cpp
static void init(const std::string& localCacheRoot);
static void setInt(const std::string& key, int value);
static int getInt(const std::string& key, int defaultValue = 0);
static void removeInt(const std::string& key);
static bool hasInt(const std::string& key);
static void setString(const std::string& key, const std::string& value);
static std::string getString(const std::string& key, const std::string& defaultValue = "");
static void removeString(const std::string& key);
static bool hasString(const std::string& key);
static void setBool(const std::string& key, bool value);
static bool getBool(const std::string& key, bool defaultValue = false);
static void removeBool(const std::string& key);
static bool hasBool(const std::string& key);
static void setFloat(const std::string& key, float value);
static float getFloat(const std::string& key, float defaultValue = 0.0f);
static void removeFloat(const std::string& key);
static bool hasFloat(const std::string& key);
static void clear();
```
