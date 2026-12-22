#pragma once
#include "ImGuiBackend.h"
#include <parallel_hashmap/phmap.h>

struct ImGuiContext;

namespace Magpie {

class DeviceResources;
class ScalingWindow;
struct OverlayWindowOption;

class ImGuiImpl {
public:
	class ContextScope {
	public:
		explicit ContextScope(ImGuiContext* context) noexcept;
		~ContextScope() noexcept;

		ContextScope(const ContextScope&) = delete;
		ContextScope& operator=(const ContextScope&) = delete;

	private:
		ImGuiContext* _prevContext = nullptr;
	};

	ImGuiImpl() = default;
	ImGuiImpl(const ImGuiImpl&) = delete;
	ImGuiImpl(ImGuiImpl&&) = delete;

	~ImGuiImpl() noexcept;

	bool Initialize(ScalingWindow& scalingWindow, DeviceResources& deviceResource) noexcept;

	ContextScope UseContext() const noexcept {
		return ContextScope(_context);
	}

	bool BuildFonts() noexcept;

	void NewFrame(
		phmap::flat_hash_map<std::string, OverlayWindowOption>& windowOptions,
		float fittsLawAdjustment,
		float dpiScale
	) noexcept;

	void Draw(POINT drawOffset) noexcept;

	void ClearStates() noexcept;

	void MessageHandler(UINT msg, WPARAM wParam, LPARAM lParam) noexcept;

	std::optional<ImVec4> GetWindowRect(const char* id) const noexcept;

	const char* GetHoveredWindowId() const noexcept;

	// 将提示窗口限制在屏幕内
	void Tooltip(
		const char* content,
		float dpiScale,
		const char* description = nullptr,
		float maxWidth = -1.0f
	) noexcept;
private:
	void _UpdateMousePos(float fittsLawAdjustment) noexcept;

	ScalingWindow* _scalingWindow = nullptr;
	ImGuiContext* _context = nullptr;
	ImGuiBackend _backend;

	phmap::flat_hash_map<std::string, ImVec4> _windowRects;
};

}
