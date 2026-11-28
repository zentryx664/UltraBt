#include "includes.hpp"
#include "ui/record_layer.hpp"
#include "ui/game_ui.hpp"
#include "ui/clickbot_layer.hpp"
#include "ui/macro_editor.hpp"
#include "ui/render_settings_layer.hpp"
#include "hacks/layout_mode.hpp"
#include "hacks/show_trajectory.hpp"

#include <Geode/loader/SettingV3.hpp>

namespace {
bool shouldHandleAction(bool down, bool repeat) {
    auto& g = Global::get();
    if (!down || repeat) return false;
    if (LevelEditorLayer::get() && !g.mod->getSettingValue<bool>("editor_keybinds")) return false;
    if (g.mod->getSettingValue<bool>("disable_keybinds")) return false;
    if (g.state != state::recording && g.mod->getSettingValue<bool>("recording_only_keybinds")) return false;
    return true;
}

void handleGameInput(size_t index, bool down, bool repeat) {
    if (repeat || index >= 6) return;
    auto& g = Global::get();
    g.heldButtons[index] = down;
    if (auto* layer = PlayLayer::get()) {
        int button = static_cast<int>(index % 3) + 1;
        bool player2 = index >= 3;
        layer->handleButton(down, button, player2);
    }
}

}

$on_mod(Loaded) {
    geode::listenForKeybindSettingPresses("keybind_open_menu",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (!shouldHandleAction(down, repeat)) return;
            auto& g = Global::get();
            if (g.layer) static_cast<RecordLayer*>(g.layer)->onClose(nullptr);
            else RecordLayer::openMenu();
        });

    geode::listenForKeybindSettingPresses("keybind_toggle_recording",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (shouldHandleAction(down, repeat)) Macro::toggleRecording();
        });

    geode::listenForKeybindSettingPresses("keybind_toggle_playing",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (shouldHandleAction(down, repeat)) Macro::togglePlaying();
        });

    geode::listenForKeybindSettingPresses("keybind_toggle_speedhack",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (shouldHandleAction(down, repeat)) Global::toggleSpeedhack();
        });

    geode::listenForKeybindSettingPresses("keybind_toggle_frame_stepper",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (shouldHandleAction(down, repeat) && PlayLayer::get())
                Global::toggleFrameStepper();
        });

    geode::listenForKeybindSettingPresses("keybind_step_frame",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (shouldHandleAction(down, repeat)) Global::frameStep();
        });

    geode::listenForKeybindSettingPresses("keybind_toggle_render",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (!shouldHandleAction(down, repeat) || !PlayLayer::get()) return;
            bool result = Renderer::toggle();
            if (result && Global::get().renderer.recording)
                Notification::create("Started Rendering", NotificationIcon::Info)->show();
            auto& g = Global::get();
            if (g.layer && static_cast<RecordLayer*>(g.layer)->renderToggle)
                static_cast<RecordLayer*>(g.layer)->renderToggle->toggle(g.renderer.recording);
        });

    geode::listenForKeybindSettingPresses("keybind_toggle_noclip",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (!shouldHandleAction(down, repeat)) return;
            auto& g = Global::get();
            bool enabled = !g.mod->getSavedValue<bool>("macro_noclip");
            g.mod->setSavedValue("macro_noclip", enabled);
            if (g.layer && static_cast<RecordLayer*>(g.layer)->noclipToggle)
                static_cast<RecordLayer*>(g.layer)->noclipToggle->toggle(enabled);
        });

    geode::listenForKeybindSettingPresses("keybind_show_trajectory",
        +[](Keybind const&, bool down, bool repeat, double) {
            if (!shouldHandleAction(down, repeat)) return;
            auto& g = Global::get();
            bool enabled = !g.mod->getSavedValue<bool>("macro_show_trajectory");
            g.mod->setSavedValue("macro_show_trajectory", enabled);
            if (g.layer && static_cast<RecordLayer*>(g.layer)->trajectoryToggle)
                static_cast<RecordLayer*>(g.layer)->trajectoryToggle->toggle(enabled);
            g.showTrajectory = enabled;
            if (!enabled) ShowTrajectory::trajectoryOff();
        });

    geode::listenForKeybindSettingPresses("keybind_game_jump_p1",
        +[](Keybind const&, bool down, bool repeat, double) { handleGameInput(0, down, repeat); });
    geode::listenForKeybindSettingPresses("keybind_game_left_p1",
        +[](Keybind const&, bool down, bool repeat, double) { handleGameInput(1, down, repeat); });
    geode::listenForKeybindSettingPresses("keybind_game_right_p1",
        +[](Keybind const&, bool down, bool repeat, double) { handleGameInput(2, down, repeat); });
    geode::listenForKeybindSettingPresses("keybind_game_jump_p2",
        +[](Keybind const&, bool down, bool repeat, double) { handleGameInput(3, down, repeat); });
    geode::listenForKeybindSettingPresses("keybind_game_left_p2",
        +[](Keybind const&, bool down, bool repeat, double) { handleGameInput(4, down, repeat); });
    geode::listenForKeybindSettingPresses("keybind_game_right_p2",
        +[](Keybind const&, bool down, bool repeat, double) { handleGameInput(5, down, repeat); });
}
