#include "time-util.h"
#include <ctime>

namespace Boo
{
    // ================= 本地时间（ctime） =================

    long long TimeUtil::nowTime()
    {
        auto now = std::chrono::system_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch());
        return ms.count();
    }

    int TimeUtil::getYear()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        return tm.tm_year + 1900;
    }

    int TimeUtil::getMonth()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        return tm.tm_mon + 1;
    }

    int TimeUtil::getDay()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        return tm.tm_mday;
    }

    int TimeUtil::getHour()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        return tm.tm_hour;
    }

    int TimeUtil::getMinute()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        return tm.tm_min;
    }

    int TimeUtil::getSecond()
    {
        std::time_t t = std::time(nullptr);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        return tm.tm_sec;
    }

    int TimeUtil::getMillisecond()
    {
        auto now = std::chrono::system_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch());
        return int(ms.count() % 1000);
    }

    // ---- 本地年月日时分秒毫秒 -> epoch 毫秒 ----

    long long TimeUtil::getMillisecond(int year)
    {
        return getMillisecond(year, 1, 1, 0, 0, 0, 0);
    }

    long long TimeUtil::getMillisecond(int year, int month)
    {
        return getMillisecond(year, month, 1, 0, 0, 0, 0);
    }

    long long TimeUtil::getMillisecond(int year, int month, int day)
    {
        return getMillisecond(year, month, day, 0, 0, 0, 0);
    }

    long long TimeUtil::getMillisecond(int year, int month, int day, int hour)
    {
        return getMillisecond(year, month, day, hour, 0, 0, 0);
    }

    long long TimeUtil::getMillisecond(int year, int month, int day, int hour, int minute)
    {
        return getMillisecond(year, month, day, hour, minute, 0, 0);
    }

    long long TimeUtil::getMillisecond(int year, int month, int day, int hour, int minute, int second)
    {
        return getMillisecond(year, month, day, hour, minute, second, 0);
    }

    long long TimeUtil::getMillisecond(int year, int month, int day,
                                       int hour, int minute, int second, int millisecond)
    {
        std::tm tm{};
        tm.tm_year = year - 1900;
        tm.tm_mon = month - 1;
        tm.tm_mday = day;
        tm.tm_hour = hour;
        tm.tm_min = minute;
        tm.tm_sec = second;
        tm.tm_isdst = -1; // 让系统判断夏令时

        std::time_t t = std::mktime(&tm); // 按本地时区解释
        if (t == static_cast<std::time_t>(-1))
            return -1;

        return static_cast<long long>(t) * 1000LL + millisecond;
    }

    // ================= UTC 时间（纯 chrono） =================

    int TimeUtil::getUTCYear()
    {
        auto now = std::chrono::system_clock::now();
        std::chrono::year_month_day ymd{
            std::chrono::floor<std::chrono::days>(now)};
        return int(ymd.year());
    }

    int TimeUtil::getUTCMonth()
    {
        auto now = std::chrono::system_clock::now();
        std::chrono::year_month_day ymd{
            std::chrono::floor<std::chrono::days>(now)};
        return unsigned(ymd.month());
    }

    int TimeUtil::getUTCDay()
    {
        auto now = std::chrono::system_clock::now();
        std::chrono::year_month_day ymd{
            std::chrono::floor<std::chrono::days>(now)};
        return unsigned(ymd.day());
    }

    int TimeUtil::getUTCHour()
    {
        auto now = std::chrono::system_clock::now();
        auto days = std::chrono::floor<std::chrono::days>(now);
        auto tod = std::chrono::hh_mm_ss{
            std::chrono::floor<std::chrono::seconds>(now) - days};
        return int(tod.hours().count());
    }

    int TimeUtil::getUTCMinute()
    {
        auto now = std::chrono::system_clock::now();
        auto days = std::chrono::floor<std::chrono::days>(now);
        auto tod = std::chrono::hh_mm_ss{
            std::chrono::floor<std::chrono::seconds>(now) - days};
        return int(tod.minutes().count());
    }

    int TimeUtil::getUTCSecond()
    {
        auto now = std::chrono::system_clock::now();
        auto days = std::chrono::floor<std::chrono::days>(now);
        auto tod = std::chrono::hh_mm_ss{
            std::chrono::floor<std::chrono::seconds>(now) - days};
        return int(tod.seconds().count());
    }

    int TimeUtil::getUTCMillisecond()
    {
        auto now = std::chrono::system_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch());
        return int(ms.count() % 1000);
    }
    long long TimeUtil::getUTCMillisecond(int year)
    {
        return getUTCMillisecond(year, 1, 1, 0, 0, 0, 0);
    }

    long long TimeUtil::getUTCMillisecond(int year, int month)
    {
        return getUTCMillisecond(year, month, 1, 0, 0, 0, 0);
    }

    long long TimeUtil::getUTCMillisecond(int year, int month, int day)
    {
        return getUTCMillisecond(year, month, day, 0, 0, 0, 0);
    }

    long long TimeUtil::getUTCMillisecond(int year, int month, int day, int hour)
    {
        return getUTCMillisecond(year, month, day, hour, 0, 0, 0);
    }

    long long TimeUtil::getUTCMillisecond(int year, int month, int day, int hour, int minute)
    {
        return getUTCMillisecond(year, month, day, hour, minute, 0, 0);
    }

    long long TimeUtil::getUTCMillisecond(int year, int month, int day, int hour, int minute, int second)
    {
        return getUTCMillisecond(year, month, day, hour, minute, second, 0);
    }

    long long TimeUtil::getUTCMillisecond(int year, int month, int day,
                                          int hour, int minute, int second, int millisecond)
    {
        // 构造 UTC 日期
        std::chrono::year_month_day ymd{
            std::chrono::year{year},
            std::chrono::month{static_cast<unsigned>(month)},
            std::chrono::day{static_cast<unsigned>(day)}};

        // 严格校验：非法日期返回 -1
        if (!ymd.ok())
            return -1;

        // 当天已过的时长
        auto tod = std::chrono::hours{hour} + std::chrono::minutes{minute} + std::chrono::seconds{second} + std::chrono::milliseconds{millisecond};

        // UTC 时间点 = UTC 日期零点 + 当天时长
        std::chrono::sys_time<std::chrono::milliseconds> tp =
            std::chrono::time_point_cast<std::chrono::milliseconds>(
                std::chrono::sys_days{ymd}) +
            tod;

        // 转成 epoch 毫秒
        return std::chrono::duration_cast<std::chrono::milliseconds>(
                   tp.time_since_epoch())
            .count();
    }

} // namespace Boo