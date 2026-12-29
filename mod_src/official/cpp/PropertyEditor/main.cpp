#include "ui/ui.h"

void P::InitialiseMod() {
    P::Hook<"init_materials_list">(InitMaterialsPreHook, 100); // 100 priority to skip init before any cells are added
    P::Hook<"init_materials_list">(InitMaterialsPostHook, -100); // -100 priority to count cells before any modded ones are added
    P::Hook<"init_biome_types">(InitBiomeTypesPreHook, 100);
    P::Hook<"init_biome_types">(InitBiomeTypesPostHook, -100);
    P::Hook<"draw_walls">(DrawWallsHook);

    imgui_api = P::GetModule<ImGuiAPI>("ImGuiAPI");
    imgui_api->RegisterUI(DrawUI);
}
