#pragma once
#include <plasmid_api.h>
#include "include/primordialis_log.h"

void RunLuaFile(lua_State *L, const std::filesystem::path& path) {
    // P::Log(COL_MUTED) << "Running " << path.filename();

    int error = luaL_loadfile(L, path.string().c_str());

    if (error != 0) {
        const char *message = lua_tostring(L, -1);

        P::PrimordialisLog(
            std::format("lua warning: {}\n", message)
        );

        P::ELog() << "lua warning: " << message;

        lua_pop(L, 1);
        return;
    }

    error = lua_pcall(L, 0, 0, 0);

    if (error != 0) {
        const char *message = lua_tostring(L, -1);

        P::PrimordialisLog(
            std::format("lua warning: {}\n", message)
        );

        P::ELog() << "lua warning: " << message;

        lua_pop(L, 1);
    }
};

int gamelua_resolve_symbol(lua_State *L) {

    auto name = lua_tostring(L, 1);
    lua_pushinteger(L, reinterpret_cast<int64_t>(nucleus->ResolveSymbol(name)));

    return 1;
}

void LuaInitHook(lua_State *L) {
    lua_pushcfunction(L, gamelua_resolve_symbol);
    lua_setglobal(L, "resolve_symbol");

    // RunLuaFile(L, P::mod_path / "api.lua");
    P::Next<void>(L);
}

inline void P::InitialiseMod() {
    P::Hook<"run_lua_init_script">(LuaInitHook, 100);
}