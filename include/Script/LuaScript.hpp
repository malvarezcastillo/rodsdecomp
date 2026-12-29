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
    s32 GetInt(const char *key);
    const char *GetString(const char *key);
    s32 GetIntField(const char *format, ...);
    const char *GetStringField(const char *format, ...);
};
