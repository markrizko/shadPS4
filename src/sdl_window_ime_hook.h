// SPDX-FileCopyrightText: Copyright 2025 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "core/libraries/ime/ime_dialog_ui.h"

namespace Frontend {

// Forward controller events to IME dialog if active
inline bool ForwardImeControllerEvent(int button, int axis, int value) {
    using namespace Libraries::ImeDialog;
    extern ImeDialogUi g_ime_dlg_ui;
    extern OrbisImeDialogStatus g_ime_dlg_status;
    if (g_ime_dlg_status == OrbisImeDialogStatus::Running) {
        g_ime_dlg_ui.OnControllerInput(button, axis, value);
        return true;
    }
    return false;
}

} // namespace Frontend
