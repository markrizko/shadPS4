// SPDX-FileCopyrightText: Copyright 2025 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include "onscreen_keyboard_layer.h"
#include <imgui.h>

namespace ImGui {

OnscreenKeyboardLayer::OnscreenKeyboardLayer(std::string& target)
    : m_target(target), m_active(false), m_selected_row(0), m_selected_col(0) {
    m_keys = {
        {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J"},
        {"K", "L", "M", "N", "O", "P", "Q", "R", "S", "T"},
        {"U", "V", "W", "X", "Y", "Z", "0", "1", "2", "3"},
        {"4", "5", "6", "7", "8", "9", "_", "-", "<", ">"},
        {"SPACE", "BACK", "ENTER"}
    };
}

void OnscreenKeyboardLayer::Draw() {
    if (!m_active) return;
    ImGui::Begin("Onscreen Keyboard", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize);
    for (size_t row = 0; row < m_keys.size(); ++row) {
        for (size_t col = 0; col < m_keys[row].size(); ++col) {
            if (row == m_selected_row && col == m_selected_col) {
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 120, 255, 255));
            }
            if (ImGui::Button(m_keys[row][col].c_str(), ImVec2(40, 40))) {
                HandleKeyPress(m_keys[row][col]);
            }
            if (row == m_selected_row && col == m_selected_col) {
                ImGui::PopStyleColor();
            }
            ImGui::SameLine();
        }
        ImGui::NewLine();
    }
    ImGui::End();
}

void OnscreenKeyboardLayer::OnControllerInput(int button, int axis, int value) {
    // Example: D-pad navigation and selection
    if (button == SDL_GAMEPAD_BUTTON_DPAD_UP) {
        m_selected_row = (m_selected_row > 0) ? m_selected_row - 1 : m_selected_row;
    } else if (button == SDL_GAMEPAD_BUTTON_DPAD_DOWN) {
        m_selected_row = (m_selected_row < (int)m_keys.size() - 1) ? m_selected_row + 1 : m_selected_row;
    } else if (button == SDL_GAMEPAD_BUTTON_DPAD_LEFT) {
        m_selected_col = (m_selected_col > 0) ? m_selected_col - 1 : m_selected_col;
    } else if (button == SDL_GAMEPAD_BUTTON_DPAD_RIGHT) {
        m_selected_col = (m_selected_col < (int)m_keys[m_selected_row].size() - 1) ? m_selected_col + 1 : m_selected_col;
    } else if (button == SDL_GAMEPAD_BUTTON_A) {
        HandleKeyPress(m_keys[m_selected_row][m_selected_col]);
    }
}

void OnscreenKeyboardLayer::HandleKeyPress(const std::string& key) {
    if (key == "SPACE") {
        m_target += " ";
    } else if (key == "BACK") {
        if (!m_target.empty()) m_target.pop_back();
    } else if (key == "ENTER") {
        Deactivate();
    } else {
        m_target += key;
    }
}

void OnscreenKeyboardLayer::Activate() {
    m_active = true;
}

void OnscreenKeyboardLayer::Deactivate() {
    m_active = false;
}

bool OnscreenKeyboardLayer::IsActive() const {
    return m_active;
}

} // namespace ImGui
