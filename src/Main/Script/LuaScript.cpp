#include "Script/LuaScript.hpp"
#include "System/Memory.hpp"
#include "System/cBuffer.hpp"

extern "C" {
#include <lauxlib.h>
int Lua_DPRINT(lua_State *);
int Lua_TraceOn(lua_State *);
int Lua_TraceOff(lua_State *);
}

#pragma thumb on

static void *LuaAlloc(void *user, void *ptr, size_t oldSize, size_t newSize);

LuaScript::LuaScript() :
    mState(NULL) {}

LuaScript::LuaScript(lua_State *state) :
    mState(state) {}

LuaScript::~LuaScript() {}

void LuaScript::Open() {
    this->Close();
    mState = lua_newstate(LuaAlloc, NULL);
    this->Register("DPRINT", Lua_DPRINT);
    this->Register("TraceOn", Lua_TraceOn);
    // Fake match: the string pool ends with four strings that nothing uses. They probably belong to code that was left out.
    this->Register("TraceOff\0"
                   "%x\0"
                   "%o\0"
                   "%d\0"
                   "Slf",
                   Lua_TraceOff);
}

void LuaScript::Close() {
    if (mState) {
        lua_close(mState);
        mState = NULL;
    }
}

bool LuaScript::LoadFile(const char *file) {
    cBuffer buffer;
    buffer.Load(file);
    bool error = luaL_loadbuffer(mState, (const char *) buffer.mData, buffer.mSize, file) != 0;
    buffer.Free();
    return error;
}

bool LuaScript::RunFile(const char *path) {
    cBuffer buffer;
    buffer.Load(path);
    bool error =
        luaL_loadbuffer(mState, (const char *) buffer.mData, buffer.mSize, path) || lua_pcall(mState, 0, LUA_MULTRET, 0);
    buffer.Free();
    return error;
}

void LuaScript::Call(s32 results, const char *function, const char *format, ...) {
    va_list args;
    va_start(args, format);
    lua_pushstring(mState, function);
    lua_gettable(mState, LUA_GLOBALSINDEX);
    s32 count = 0;
    if (format) {
        for (;;) {
            if (!*format) {
                break;
            }
            if (*format != '%') {
                ++format;
                continue;
            }
            if (!*++format) {
                break;
            }
            switch (*format) {
                case 'c':
                case 'd':
                case 'x':
                    lua_pushnumber(mState, va_arg(args, int));
                    ++count;
                    break;
                case 'f': {
                    double value = va_arg(args, double);
                    lua_pushnumber(mState, value);
                    ++count;
                    break;
                }
                case 's':
                    lua_pushstring(mState, va_arg(args, const char *));
                    ++count;
                    break;
            }
            ++format;
        }
    }
    va_end(args);
    lua_call(mState, count, results);
}

s32 LuaScript::GetIntField(const char *format, ...) {
    va_list args;
    va_start(args, format);
    s32 depth = this->PushFields(format, args);
    va_end(args);
    s32 value = this->GetInt(-1);
    lua_pop(mState, depth);
    return value;
}

fx32 LuaScript::GetFixedField(const char *format, ...) {
    va_list args;
    va_start(args, format);
    s32 depth = this->PushFields(format, args);
    va_end(args);
    float value = this->GetFloat(-1);
    fx32 result = FX32_CONST(value);
    lua_pop(mState, depth);
    return result;
}

const char *LuaScript::GetStringField(const char *format, ...) {
    va_list args;
    va_start(args, format);
    s32 depth = this->PushFields(format, args);
    va_end(args);
    const char *value = this->GetString(-1);
    lua_pop(mState, depth);
    return value;
}

lua_Number LuaScript::GetNumber(const char *key) {
    lua_getfield(mState, -1, key);
    lua_Number value = lua_tonumber(mState, -1);
    lua_pop(mState, 1);
    return value;
}

s32 LuaScript::GetInt(const char *key) {
    return (s32) this->GetNumber(key);
}

const char *LuaScript::GetString(const char *key) {
    lua_getfield(mState, -1, key);
    const char *value = this->GetString(-1);
    lua_pop(mState, 1);
    return value;
}

s32 LuaScript::PushFields(const char *format, va_list args) {
    s32 index = LUA_GLOBALSINDEX;
    s32 count = 0;
    for (;;) {
        if (!*format) {
            break;
        }
        if (*format != '%') {
            ++format;
            continue;
        }
        if (!*++format) {
            break;
        }
        switch (*format) {
            case 'c':
            case 'd':
            case 'x':
                lua_rawgeti(mState, index, va_arg(args, int));
                index = -1;
                ++count;
                break;
            case 's':
                lua_getfield(mState, index, va_arg(args, const char *));
                index = -1;
                ++count;
                break;
        }
        ++format;
    }
    return count;
}

int Lua_DPRINT(lua_State *) {
    return 0;
}

int Lua_TraceOn(lua_State *) {
    return 0;
}

int Lua_TraceOff(lua_State *) {
    return 0;
}

static void *LuaAlloc(void *, void *ptr, size_t, size_t newSize) {
    if (!newSize) {
        Memory::Free(ptr);
        return NULL;
    }
    return Memory::Realloc(0, ptr, newSize, NULL, 0);
}
