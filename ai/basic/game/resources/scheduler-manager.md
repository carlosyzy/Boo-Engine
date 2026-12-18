# scheduler-manager.h

[engine/core/scheduler/scheduler-manager.h](../../../../engine/core/scheduler/scheduler-manager.h)

```cpp
SchedulerManager();
~SchedulerManager();
int schedule(std::function<void()> callBack, float interval);
int scheduleOnce(std::function<void()> callBack, float interval);
void unschedule(int scheduleID);
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void update(float dt);
```
