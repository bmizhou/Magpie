#pragma once
#include "Event.h"
#include "ScalingOptions.h"
#include "ScalingRuntime.h"
#include "Singleton.h"
#include <atomic>
#include <memory>
#include <unordered_map>
#include <vector>
#include <winrt/Magpie.h>

namespace Magpie {

struct Profile;

class ScalingService : public Singleton<ScalingService> {
	friend Singleton<ScalingService>;

public:
	~ScalingService();

	void Initialize();

	void Uninitialize() noexcept;

	void StartTimer(bool windowedMode);

	void StopTimer();

	bool IsTimerOn() const noexcept {
		return _curCountdownSeconds > 0;
	}

	bool IsTimerOn(bool windowedMode) const noexcept {
		return IsTimerOn() && windowedMode == _isCurCountdownWindowedMode;
	}

	double TimerProgress() const noexcept {
		return SecondsLeft() / _curCountdownSeconds;
	}

	double SecondsLeft() const noexcept;

	bool IsScaling() const noexcept;

	// 强制重新检查前台窗口
	void CheckForeground();

	Event<bool, bool> IsTimerOnChanged;
	Event<double> TimerTick;
	Event<bool> IsScalingChanged;

private:
	ScalingService() = default;

	void _ShortcutService_ShortcutPressed(winrt::Magpie::ShortcutAction action);

	void _CountDownTimer_Tick(const winrt::DispatcherQueueTimer&, const winrt::IInspectable&);

	void _CheckForegroundTimer_Tick(const winrt::DispatcherQueueTimer&, const winrt::IInspectable&);

	struct RuntimeSlot {
		std::unique_ptr<ScalingRuntime> runtime;
		std::atomic<uint64_t> generation{ 0 };
		HWND hwndSrc = NULL;
	};

	void _ScalingRuntime_StateChanged(std::shared_ptr<RuntimeSlot> slot, HWND hwndSrc, uint64_t generation, ScalingState value);

	void _HandleScaleAction(HWND hWnd, bool windowedMode);

	void _ScaleForegroundWindow(bool windowedMode);

	void _StartScale(HWND hWnd, const Profile& profile, bool windowedMode, bool force);

	ScalingError _StartScaleImpl(HWND hWnd, const Profile& profile, bool windowedMode, bool force);

	std::shared_ptr<RuntimeSlot> _FindSlot(HWND hWnd) const noexcept;

	std::shared_ptr<RuntimeSlot> _AcquireSlot(HWND hWnd);

	ScalingRuntime* _GetTargetRuntime() const noexcept;

	std::unordered_map<HWND, std::shared_ptr<RuntimeSlot>> _scalingRuntimes;
	// 复用空闲的 ScalingRuntime 线程，避免每次切换快捷键都销毁/重建线程并触发嵌套消息循环重入
	std::vector<std::shared_ptr<RuntimeSlot>> _idleRuntimes;
	bool _initialized = false;

	winrt::DispatcherQueueTimer _countDownTimer{ nullptr };
	winrt::DispatcherQueueTimer _checkForegroundTimer{ nullptr };

	Event<winrt::Magpie::ShortcutAction>::EventRevoker _shortcutActivatedRevoker;

	std::chrono::steady_clock::time_point _timerStartTimePoint;

	uint32_t _curCountdownSeconds = 0;
	bool _isCurCountdownWindowedMode = false;

	// 1. 避免重复检查同一个窗口
	// 2. 用户使用热键退出全屏后暂时阻止该窗口自动放大
	HWND _hwndChecked = NULL;
};

}
