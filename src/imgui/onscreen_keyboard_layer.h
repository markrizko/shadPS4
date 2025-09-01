// SPDX-FileCopyrightText: Copyright 2025 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once
#include "imgui_layer.h"
#include <string>
#include <vector>

namespace ImGui {

class OnscreenKeyboardLayer : public Layer {
public:
    OnscreenKeyboardLayer(std::string& target);
    void Draw() override;
    void OnControllerInput(int button, int axis, int value);
    void Activate();
    void Deactivate();
    bool IsActive() const;
private:
    std::string& m_target;
    bool m_active = false;
    int m_selected_row = 0;
    int m_selected_col = 0;
    std::vector<std::vector<std::string>> m_keys;
    void HandleKeyPress(const std::string& key);
};

} // namespace ImGui
