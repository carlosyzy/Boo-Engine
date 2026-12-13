#pragma once
#include <functional>
#include <unordered_map>
#include <cstdint>
#include <string>
namespace Boo
{
	struct ScheduleInfo
	{
		std::function<void()> callBack;
		float interval;
		float time;
		bool isOnce;
		ScheduleInfo()
			: callBack(), interval(0.0f), time(0.0f), isOnce(false)
		{
		}
		ScheduleInfo(std::function<void()> f, float in, bool once)
		{
			this->callBack = f;
			this->interval = in;
			this->isOnce = once;
			this->time = 0.0f;
		}
	};
	/**
	 * @brief 调度器管理器
	 */
	class SchedulerManager
	{
	private:
		// 调度器相关
        uint64_t _scheduleNextID_ = 0;
        std::unordered_map<int, ScheduleInfo> _schedules;
		std::vector<int> _scheduleClearCaches;
	public:
		SchedulerManager();
		~SchedulerManager();
		
        int schedule(std::function<void()> callBack, float interval);
        int scheduleOnce(std::function<void()> callBack, float interval);
        void unschedule(int scheduleID);
		void update(float dt);
	};
}