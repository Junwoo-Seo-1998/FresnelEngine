#pragma once
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include "imgui.h"
#include "Core/Utils/Math.h"

namespace WebLayout
{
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
		const ImVec2 disp = ImGui::GetIO().DisplaySize;
		const bool compact = IsCompactScreen();
		if (compact)
		{
			ImGui::SetNextWindowPos(ImVec2(8.f, 8.f), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowSize(ImVec2(std::max(220.f, disp.x - 16.f), 0.f), ImGuiCond_FirstUseEver);
		}
		else
		{
			const float w = 248.f;
			ImGui::SetNextWindowPos(ImVec2(std::max(12.f, disp.x - w - 12.f), 12.f), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowSize(ImVec2(w, 0.f), ImGuiCond_FirstUseEver);
		}
	}

	inline void SetupControlWindow()
	{
		const ImVec2 disp = ImGui::GetIO().DisplaySize;
		const bool compact = IsCompactScreen();
		if (compact)
		{
			const float w = std::min(disp.x - 16.f, 360.f);
			const float h = std::max(260.f, disp.y * 0.52f);
			ImGui::SetNextWindowPos(ImVec2(8.f, 76.f), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowSize(ImVec2(w, h), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowCollapsed(true, ImGuiCond_FirstUseEver);
		}
		else
		{
			const float w = 330.f;
			const float h = std::min(std::max(300.f, disp.y - 24.f), 760.f);
			ImGui::SetNextWindowPos(ImVec2(12.f, 12.f), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowSize(ImVec2(w, h), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowCollapsed(false, ImGuiCond_FirstUseEver);
		}
	}

	inline ImVec2 SetupFrameBuffersWindow()
	{
		const ImVec2 disp = ImGui::GetIO().DisplaySize;
		const bool compact = IsCompactScreen();
		if (compact)
		{
			const float thumb = std::max(54.f, std::min(72.f, (disp.x - 56.f) / 4.0f));
			ImGui::SetNextWindowPos(ImVec2(8.f, 114.f), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowCollapsed(true, ImGuiCond_FirstUseEver);
			return ImVec2(thumb, thumb);
		}
		else
		{
			const float thumb = 74.f;
			const float w = thumb * 4.0f + 42.f;
			ImGui::SetNextWindowPos(ImVec2(std::max(12.f, disp.x - w - 12.f), 82.f), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowCollapsed(false, ImGuiCond_FirstUseEver);
			return ImVec2(thumb, thumb);
		}
	}
}
