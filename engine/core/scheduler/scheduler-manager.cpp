#include "scheduler-manager.h"
namespace Boo
{
	SchedulerManager::SchedulerManager()
	{
	}
	SchedulerManager::~SchedulerManager()
	{
	}
	/**
	 * @brief 调度器管理器
	 */
	int SchedulerManager::schedule(std::function<void()> callBack, float interval)
	{
		int scheduleID = _scheduleNextID_++;
		_schedules[scheduleID] = ScheduleInfo(callBack, interval, false);
		return scheduleID;
	}
	int SchedulerManager::scheduleOnce(std::function<void()> callBack, float interval)
	{
		int scheduleID = _scheduleNextID_++;
		_schedules[scheduleID] = ScheduleInfo(callBack, interval, true);
		return scheduleID;
	}
	void SchedulerManager::unschedule(int scheduleID)
	{
		this->_scheduleClearCaches.push_back(scheduleID);
	}
	void SchedulerManager::update(float dt)
	{
		// 清除已标记的调度
		// 清除计数器
		for (auto &scheduleId : this->_scheduleClearCaches)
		{
			this->_schedules.erase(scheduleId);
		}
		this->_scheduleClearCaches.clear();

		// 待修复
		for (auto it = this->_schedules.begin(); it != this->_schedules.end(); ++it)
		{
			ScheduleInfo &info = it->second;
			if (info.callBack == nullptr)
			{
				// 实例或函数为空，标记清除
				this->_scheduleClearCaches.push_back(it->first);
				continue;
			}
			info.time += dt;
			if (info.time >= info.interval)
			{
				info.time = 0.0f;
				info.callBack();
				bool isOnce = info.isOnce;
				if (isOnce)
				{
					this->_scheduleClearCaches.push_back(it->first);
				}
			}
		}
	}
}