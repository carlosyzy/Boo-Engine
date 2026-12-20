#pragma once
#include "core/game.h"
#include "core/event/event.h"
#include "core/screen/screen.h"
#include "core/input/input.h"
#include "core/asset/asset-manager.h"
#include "core/audio/audio-manager.h"
#include "core/profiler/profiler.h"
#include "core/scheduler/scheduler-manager.h"
#include "core/animation/animation-manager.h"
namespace Boo
{
	class Game;
	class Event;
	class View;
	class Profiler;
	class Input;
	class AssetManager;
	class AudioManager;
	class SchedulerManager;
	class AnimationManager;
	/**
	 * @brief 引擎版本
	 */
	const extern std::string version;
	/**
	 * @brief 游戏系统
	 */
	extern Game *game;
	/**
	 * @brief 事件系统
	 */
	extern Event *event;
	/**
	 * @brief 屏幕系统
	 */
	extern Screen *screen;
	/**
	 * @brief 资产系统
	 */
	extern AssetManager *assetManager;
	/**
	 * @brief 性能分析系统
	 */
	extern Profiler *profiler;
	/**
	 * @brief 输入系统
	 */
	extern Input *input;
	/**
	 * @brief 音频系统
	 */
	extern AudioManager *audioManager;
	/**
	 * @brief 调度器系统
	 */
	extern SchedulerManager *schedulerManager;
	/**
	 * @brief 动画系统
	 */
	extern AnimationManager *animationManager;

}