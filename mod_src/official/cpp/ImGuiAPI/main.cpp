#include <imgui_internal.h>

#include "plasmid_api.h"
#include "imgui_setup.h"

static std::vector<void(*)()> ui_callbacks;

static void RegisterUI(void (*callback)()) {
    ui_callbacks.push_back(callback);
}

static void UnregisterUI(void (*callback)()) {
    std::erase(ui_callbacks, callback);
}

inline ImGuiAPI imgui_api{
    nullptr,
    RegisterUI,
    UnregisterUI,
};

static bool show_demo_window = false;
static bool show_welcome_window = true;

void DrawUI() {
    imgui_api.context = ImGui::GetCurrentContext();
    // P::Log() << "Context: " << imgui_api.context << '\n';

    if (show_welcome_window) {
        ImGui::Begin("Welcome", &show_welcome_window);
        ImGui::Text("If you see this, it means that ImGui is working properly!");
        ImGui::Separator();
        ImGui::Checkbox("Open demo window", &show_demo_window);
        ImGui::Separator();
        ImGui::Text("Feel free to close this window.");
        ImGui::End();
    }

    if (show_demo_window) {
        ImGui::ShowDemoWindow(&show_demo_window);
    }

    for (auto callback: ui_callbacks) {
        callback();
    }
}

void P::InitialiseMod() {
    P::RegisterModule("ImGuiAPI", &imgui_api);
    do_imgui_hooks();
}
