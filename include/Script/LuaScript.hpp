#pragma once

#include "types.h"

extern "C" {
#include <lua.h>
}

class LuaScript {
public:
    /* 00 */ lua_State *mState;
    /* 04 */ u8 mUnk_04[0x64];
    /* 68 */

    LuaScript();
    LuaScript(lua_State *state);
    ~LuaScript();
    void Open();
    void Close();
    bool RunFile(const char *path);
    void GetGlobal(const char *key) {
        lua_getglobal(mState, key);
    }
    BOOL IsRunning() {
        lua_Debug frame;
        return lua_getstack(mState, 0, &frame) || lua_gettop(mState);
    }
    s32 GetMemoryUsage() {
        return lua_gc(mState, LUA_GCCOUNTB, 0) + (lua_gc(mState, LUA_GCCOUNT, 0) << 10);
    }
    s32 GetInt(const char *key);
    const char *GetString(const char *key);
    s32 GetIntField(const char *format, ...);
    const char *GetStringField(const char *format, ...);
};
