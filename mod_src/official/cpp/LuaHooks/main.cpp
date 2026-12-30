#pragma once
#include <plasmid_api.h>

#include "generated/game_functions/creatures.h"

void player_brain_hook(P::body *self) {
    auto L = P::w->console_L;

    P::Next<void>(self);

    lua_getglobal(L, "player_brain_callback");
    lua_pushnumber(L, self->id);
    lua_call(L,0,0);
}

void player_spawn_func(P::body *self, P::real_2 pos) {
    auto L = P::w->console_L;

    lua_getglobal(L,"player_spawn_callback");
    lua_pushnumber(L, self->id);
    lua_call(L,0,0);
}

int player_spawn_callback(lua_State *L) {
    return 1;
}

int player_brain_callback(lua_State *L) {
    return 1;
}

void LuaInitHook(lua_State *L) {
    lua_pushcfunction(L, player_spawn_callback);
    lua_setglobal(L, "player_spawn_callback");
    lua_pushcfunction(L, player_brain_callback);
    lua_setglobal(L, "player_brain_callback");

    P::Next<void>(L);
}

void init_creature_list_hook() {
    P::Next<void>();

    auto plr_index = P::get_creature_index(P::str_to_id("PLYR"));
    P::creature_list[plr_index].spawn_func = player_spawn_func;
}

inline void P::InitialiseMod() {
    P::Hook<"run_lua_init_script">(LuaInitHook);
    P::Hook<"init_creature_list">(init_creature_list_hook);
    P::Hook<"player_brain">(player_brain_hook);
}