#include "boo.h"
#include <iostream>
namespace Boo
{
	/**
	 * @brief 引擎版本
	 */
	const std::string version = "v1.0.1";
	/**
	 * @brief 游戏系统
	 */
	Game *game = nullptr;
	/**
	 * @brief 事件系统
	 */
	Event *event = nullptr;
	/**
	 * @brief 屏幕系统
	 */
	Screen *screen = nullptr;
	/**
	 * @brief 资产系统
	 */
	AssetManager *assetManager = nullptr;
	/**
	 * @brief 性能分析系统
	 */
	Profiler *profiler = nullptr;
	/**
	 * @brief 输入系统
	 */
	Input *input = nullptr;
	/**
	 * @brief 音频系统
	 */
	AudioManager *audioManager = nullptr;
	/**
	 * @brief 调度器系统
	 */
	SchedulerManager *schedulerManager = nullptr;
	/**
	 * @brief 动画系统
	 */
	AnimationManager *animationManager = nullptr;
}