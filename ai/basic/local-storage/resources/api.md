# 本地缓存与时间 API

## local-util.h

[common/engine/core/util/local-util.h](../../../../engine/core/util/local-util.h)

```cpp
static void init();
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

## time-util.h

[common/engine/core/util/time-util.h](../../../../engine/core/util/time-util.h)

```cpp
static long long nowTime();
static int getYear();
static int getMonth();
static int getDay();
static int getHour();
static int getMinute();
static int getSecond();
static int getMillisecond();
static long long getMillisecond(int year);
static long long getMillisecond(int year, int month);
static long long getMillisecond(int year, int month, int day);
static long long getMillisecond(int year, int month, int day, int hour);
static long long getMillisecond(int year, int month, int day, int hour, int minute);
static long long getMillisecond(int year, int month, int day, int hour, int minute, int second);
static long long getMillisecond(int year, int month, int day, int hour, int minute, int second, int millisecond);
static int getUTCYear();
static int getUTCMonth();
static int getUTCDay();
static int getUTCHour();
static int getUTCMinute();
static int getUTCSecond();
static int getUTCMillisecond();
static long long getUTCMillisecond(int year);
static long long getUTCMillisecond(int year, int month);
static long long getUTCMillisecond(int year, int month, int day);
static long long getUTCMillisecond(int year, int month, int day, int hour);
static long long getUTCMillisecond(int year, int month, int day, int hour, int minute);
static long long getUTCMillisecond(int year, int month, int day, int hour, int minute, int second);
static long long getUTCMillisecond(int year, int month, int day, int hour, int minute, int second, int millisecond);
```
