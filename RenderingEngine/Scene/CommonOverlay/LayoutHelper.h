#pragma once
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include "imgui.h"
#include "Core/Utils/Math.h"

namespace WebLayout
{
	struct ResponsiveState
	{
		int lastFrame = -1;
		ImVec2 prevDisp = ImVec2(0.f, 0.f);
		bool prevCompact = false;
		bool resizedThisFrame = false;
		bool modeChangedThisFrame = false;
	};

	inline ResponsiveState& GetState()
	{
		static ResponsiveState state;
		const int frame = ImGui::GetFrameCount();
		if (state.lastFrame != frame)
		{
			state.lastFrame = frame;
			const ImVec2 disp = ImGui::GetIO().DisplaySize;
			const bool compact = disp.x < 768.0f;
			const bool firstFrame = (state.prevDisp.x <= 0.f || state.prevDisp.y <= 0.f);
			const bool sizeChanged = (std::fabs(disp.x - state.prevDisp.x) > 1.0f || std::fabs(disp.y - state.prevDisp.y) > 1.0f);

			state.resizedThisFrame = firstFrame || sizeChanged;
			state.modeChangedThisFrame = firstFrame || (compact != state.prevCompact);
			state.prevDisp = disp;
			state.prevCompact = compact;
		}
		return state;
	}

	inline bool IsCompactScreen()
	{
		return ImGui::GetIO().DisplaySize.x < 768.0f;
	}

	inline glm::mat4 BuildResponsivePerspective(int width, int height)
	{
		if (width <= 0 || height <= 0)
			return Math::BuildPerspectiveProjectionMatrixFovy(glm::radians(45.f), 1.f, 0.1f, 1000.f);
		const float aspect = static_cast<float>(width) / static_cast<float>(height);
		float fovy = glm::radians(45.f);
		if (aspect < 1.0f)
		{
			const float halfTan = std::tan(glm::radians(22.5f)) / std::max(aspect, 0.45f);
			fovy = std::min(2.0f * std::atan(halfTan), glm::radians(82.f));
		}
		return Math::BuildPerspectiveProjectionMatrixFovy(fovy, aspect, 0.1f, 1000.f);
	}

	inline void SetupSceneControlWindow()
	{
		const ResponsiveState& st = GetState();
		const ImGuiCond cond = st.resizedThisFrame ? ImGuiCond_Always : ImGuiCond_FirstUseEver;
		const ImVec2 disp = ImGui::GetIO().DisplaySize;
		const bool compact = IsCompactScreen();
		if (compact)
		{
			ImGui::SetNextWindowPos(ImVec2(8.f, 8.f), cond);
			ImGui::SetNextWindowSize(ImVec2(std::max(220.f, disp.x - 16.f), 0.f), cond);
		}
		else
		{
			const float w = 248.f;
			ImGui::SetNextWindowPos(ImVec2(std::max(12.f, disp.x - w - 12.f), 12.f), cond);
			ImGui::SetNextWindowSize(ImVec2(w, 0.f), cond);
		}
	}

	inline void SetupControlWindow()
	{
		const ResponsiveState& st = GetState();
		const ImGuiCond cond = st.resizedThisFrame ? ImGuiCond_Always : ImGuiCond_FirstUseEver;
		const ImVec2 disp = ImGui::GetIO().DisplaySize;
		const bool compact = IsCompactScreen();
		if (compact)
		{
			const float w = std::min(disp.x - 16.f, 374.f);
			const float h = std::max(220.f, disp.y * 0.52f);
			ImGui::SetNextWindowPos(ImVec2(8.f, 76.f), cond);
			ImGui::SetNextWindowSize(ImVec2(w, h), cond);
			if (st.modeChangedThisFrame)
				ImGui::SetNextWindowCollapsed(true, ImGuiCond_Always);
		}
		else
		{
			const float w = std::min(368.f, std::max(280.f, disp.x * 0.34f));
			const float h = std::min(std::max(260.f, disp.y - 24.f), 760.f);
			ImGui::SetNextWindowPos(ImVec2(12.f, 12.f), cond);
			ImGui::SetNextWindowSize(ImVec2(w, h), cond);
			if (st.modeChangedThisFrame)
				ImGui::SetNextWindowCollapsed(false, ImGuiCond_Always);
		}
	}

	inline ImVec2 SetupFrameBuffersWindow()
	{
		const ResponsiveState& st = GetState();
		const ImGuiCond cond = st.resizedThisFrame ? ImGuiCond_Always : ImGuiCond_FirstUseEver;
		const ImVec2 disp = ImGui::GetIO().DisplaySize;
		const bool compact = IsCompactScreen();
		if (compact)
		{
			const float thumb = std::max(54.f, std::min(72.f, (disp.x - 56.f) / 4.0f));
			ImGui::SetNextWindowPos(ImVec2(8.f, 114.f), cond);
			if (st.modeChangedThisFrame)
				ImGui::SetNextWindowCollapsed(true, ImGuiCond_Always);
			return ImVec2(thumb, thumb);
		}
		else
		{
			const float maxThumb = std::max(48.f, (disp.x * 0.30f - 42.f) / 4.0f);
			const float thumb = std::min(74.f, maxThumb);
			const float w = thumb * 4.0f + 42.f;
			ImGui::SetNextWindowPos(ImVec2(std::max(12.f, disp.x - w - 12.f), 82.f), cond);
			if (st.modeChangedThisFrame)
				ImGui::SetNextWindowCollapsed(false, ImGuiCond_Always);
			return ImVec2(thumb, thumb);
		}
	}
}
