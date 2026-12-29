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
    void Register(const char *name, lua_CFunction fn) {
        lua_register(mState, name, fn);
    }
    s32 GetCount() {
        return lua_gettop(mState);
    }
    s32 GetInt(s32 index) {
        return (s32) lua_tonumber(mState, index);
    }
    float GetFloat(s32 index) {
        return (float) lua_tonumber(mState, index);
    }
    bool GetBool(s32 index) {
        return lua_toboolean(mState, index) != 0;
    }
    const char *GetString(s32 index) {
        return lua_tostring(mState, index);
    }
    void PushInt(s32 value) {
        lua_pushnumber(mState, value);
    }
    void PushFloat(float value) {
        lua_pushnumber(mState, value);
    }
    void PushBool(bool value) {
        lua_pushboolean(mState, value);
    }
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
