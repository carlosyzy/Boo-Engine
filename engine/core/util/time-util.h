#pragma once
#include <chrono>
#include <ctime>

namespace Boo
{

   class TimeUtil
   {
   public:
      /**
       * @brief 获取当前时间戳（毫秒级）
       *
       * @return long long 当前时间戳（毫秒级）
       */
      static long long nowTime();
      // 本地时间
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

      // UTC 时间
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
   };
} // namespace Boo
