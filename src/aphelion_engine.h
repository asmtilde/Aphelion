/**
 * Aphelion Game Engine - Core Library
 * Copyright (c) 2025 Jack Spencer
 */

#ifndef APHELION_ENGINE_H
#define APHELION_ENGINE_H

#include <raylib.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#if defined(_WIN32)
    #include <direct.h>
    #include <windows.h>
#else   
    #include <sys/stat.h>
    #include <sys/types.h>
    #include <errno.h>
    #include <dirent.h>
#endif

#define APHELION_VERSION "alpha7"
#define APHELION_VERSION_MAJOR 0
#define APHELION_VERSION_MINOR 7
#define APHELION_MAX_MEM_SLOTS 4096

// Aphelion Structs
typedef struct {
    char title[256];
    char author[256];
    int width;
    int height;
    int fps;
    char api_version[32];
    char script[512];
    int exit_key;
    bool fullscreen;
    bool resizable;
    bool vsync;
} APHConfig;

typedef struct {
    lua_State *L;
    int should_quit;
    APHConfig config;
    int debug;
    int mem[APHELION_MAX_MEM_SLOTS];
} APHEngine;

// Lua Structs
typedef struct { 
    Texture2D tex; 
    bool valid;
} LuaTexture;

typedef struct { 
    Sound snd; 
    bool valid;
} LuaSound;

typedef struct { 
    Music mus; 
    bool valid;
} LuaMusic;

// Macros
#define CLAMP(value, min, max) ((value) < (min) ? (min) : ((value) > (max) ? (max) : (value)))

// Configuration functions
void aph_config_defaults(APHConfig *cfg);
void aph_config_load_from_file(APHConfig *cfg, const char *filename);

// Engine lifecycle
APHEngine *aph_engine_create(const APHConfig *config);
void aph_engine_destroy(APHEngine *engine);
int aph_engine_load_script(APHEngine *engine, const char *filename);
void aph_engine_call_function(APHEngine *engine, const char *func_name);
void aph_engine_call_function_arg(APHEngine *engine, const char *func_name, double arg);

// Custom function registration
typedef int (*APHLuaFunction)(lua_State *L);
void aph_engine_register_function(APHEngine *engine, const char *name, APHLuaFunction func);
void aph_engine_register_constant(APHEngine *engine, const char *name, int value);

// Engine control
int aph_engine_should_quit(APHEngine *engine);
void aph_engine_set_debug(APHEngine *engine, int debug);
int aph_engine_get_debug(APHEngine *engine);

#endif
