#include <cstdio>
#include <stdlib.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdarg.h>
#include <pthread.h>
#include <string.h>

#include <SDL2/SDL.h>

#include "audio.h"
#include "bana.h"
#include "camera.h"
#include "gl.h"
#include "hasp.h"
#include "input.h"
#include "net.h"
#include "nuinput.h"
#include "mq.h"
#include "window.h"
#include "touch.h"
#include "realbana.h"
#include "respatch.h"

#include "shared/config.h"
#include "shared/line.h"
#include "shared/gspatch.h"

#include <glad/gl.h>

#define DllExport __declspec(dllexport)

int jmp_fork()
{
    return 1;
}


void Sys_LogMes(int* a1, int type, char *msg, ...)
{
    switch (type)
    {
    case 1:
    {
        printf("[INF] ");
        break;
    }
    case 2:
    {
        printf("[WRN] ");
        break;
    }
    case 3:
    {
        printf("[SYS] ");
        break;
    }
    case 4:
    {
        printf("[ERR] ");
        break;
    }
    }

    va_list va;
    va_start(va, msg);
    vprintf(msg, va);
    va_end(va);
}

int althman_get_my_pid()
{
    return (int)pthread_self();
}

char *(__cdecl *old_getenv)(const char *name);
char *jmp_getenv(const char *name)
{
    if (strcmp(name, "__NU_SCREEN_WINDOWED") == 0)
        return (char *)"1";
    return old_getenv(name);
}

int __attribute__((regparm(3))) send_command(int a1, int a2, int a3, int a4, char *)
{
    /*switch (a2) {
        // Set priority
        case 30: {
            struct sched_param param;
            param.sched_priority = a4;
            pthread_setschedparam((pthread_t)a1, a3, &param);
            break;
        }
    }*/
    return 0;
}

void(__cdecl *old_glTexParameteri)(GLenum target, GLenum pname, GLenum param);
void jmp_glTexParameteri(GLenum target, GLenum pname, GLenum param)
{
    if (param == GL_CLAMP)
        param = GL_CLAMP_TO_EDGE;
    old_glTexParameteri(target, pname, param);
}

void *lib_cg_so = NULL;
void *lib_cgGL_so = NULL;
void *lib_curl = NULL;

extern "C"
{
    DllExport void OnInitialize(int version, void **func_tables)
    {
        printf("Plugin OnInitialize\n");

        Line::Init(func_tables);

        config.load();

        SDL_SetMainReady();

        if (config.inputPsHidApi) {
            SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS4, "1");
            SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS4_RUMBLE, "1");
            SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS5, "1");
            SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS5_RUMBLE, "1");
        }

        if (config.inputBackground)
        {
            SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
        }
        else
        {
            SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "0");
        }

        if (config.inputRawInput) {
            SDL_SetHint(SDL_HINT_JOYSTICK_THREAD, "1");
            SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "1");
        } else {
            SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");
        }

        if (SDL_Init(SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS | SDL_INIT_AUDIO | SDL_INIT_VIDEO) != 0)
        {
            printf("Can't initialize SDL2: %s\n", SDL_GetError());
            return;
        }

        int mappingsLoaded = SDL_GameControllerAddMappingsFromFile("gamecontrollerdb.txt");
        printf("Loaded %d controller mappings\n", mappingsLoaded == -1 ? 0 : mappingsLoaded);

        SDL_GameControllerEventState(SDL_ENABLE);
        SDL_JoystickEventState(SDL_ENABLE);

        printf("Initialized SDL2\n");

        window_init();

        lib_curl = dlopen("libcurl.dll", RTLD_NOW);
        if (!lib_curl)
            printf("can't load libcurl.dll\n");

        lib_cg_so = dlopen("cg.dll", RTLD_NOW);
        if (!lib_cg_so)
            printf("can't load cg.dll\n");

        lib_cgGL_so = dlopen("cgGL.dll", RTLD_NOW);
        if (!lib_cgGL_so)
            printf("can't load cgGL.dll\n");
    }

    DllExport void OnPreExecute(const char *lib_name, uintptr_t base_address)
    {
        printf("Plugin OnPreExecute %s\n", lib_name);

        if (strcmp(lib_name, "WMN5r") == 0)
        {
            if (config.bana)
                bana_init();
            if (config.camera)
                camera_init();

            char serial[13];
            snprintf(serial, sizeof(serial), "%s%d%06d", "28463", config.terminal ? 1 : 0, config.serialDigits);
            hasp_init(serial);
            
            if (config.input)
                input_init();
            net_init();
            if (config.touch)
                touch_init();
            if (config.realBana)
                realbana_init();
            if (config.resPatch)
                respatch_init();

            Line::Hook((void *)0x80bc9f0, (void *)Sys_LogMes);
            Line::Hook((void *)0x80bcad0, (void *)Sys_LogMes);

            Line::Hook((void *)0x8056c4c, (void *)jmp_fork);
            Line::Hook((void *)0xa8557a0, (void *)althman_get_my_pid);
            Line::Hook((void *)0x80558bc, (void *)jmp_getenv, (void **)&old_getenv);

            Line::Hook((void *)0x8055acc, (void *)jmp_glTexParameteri, (void **)&old_glTexParameteri);

            Line::Hook((void *)0xa855570, (void *)send_command);

            // mucha redirect
            Line::PatchString((void *)0xaafecc8, config.networkMuchaHost);
            Line::PatchString((void *)0xaafecec, config.networkMuchaHost);
            if (config.networkMuchaPort != 0) {
                Line::PatchSimpleType<uint16_t>((void*)(0x81deadc + 7), config.networkMuchaPort);
                Line::PatchSimpleType<uint16_t>((void*)(0x81ded4f + 7), config.networkMuchaPort);
            }

            // disable ssl verify (mucha)
            Line::Patch((void *)0xaa7de20, {0x90, 0x90, 0x90}); // test byte ptr [edx],01 nop
            
            // disable ssl verification
            Line::Patch((void*)0xa759f12, { 0xE9, 0x51, 0x01, 0x00, 0x00 });

            if (!config.terminalProxy)
            {
                if (config.terminal)
                {
                    /// Disable proxy because it locks the game
                    Line::Patch((void *)0x827ef7c, {0x90,
                                                    0x90,
                                                    0x90,
                                                    0x90,
                                                    0x90});
                    // dont set rpc to 0.0.0.0
                    Line::Patch((void *)0x827e7f8, {0x90, 0x90, 0x90, 0x90, 0x90, 0x90});
                }

                // disable using terminal proxy
                Line::Patch((void *)0x827e809, {0x90, 0x90, 0x90, 0x90, 0x90, 0x90});
            }

            gspatch_from_file("gspatch.toml");
        }
    }

    DllExport bool OnDlOpen(const char *lib_name, void **result)
    {
        printf("OnDlOpen %s\n", lib_name);

        if (audio_dlopen(lib_name, result))
            return true;
        if (nuinput_dlopen(lib_name, result))
            return true;

        *result = NULL;
        return true;
    }

    DllExport bool OnDlSym(void *handle, const char *symbol, void **result)
    {
        printf("OnDlSym %s\n", symbol);

        if (audio_dlsym(handle, symbol, result))
            return true;
        if (nuinput_dlsym(handle, symbol, result))
            return true;

        return false;
    }

    DllExport bool OnResolveSymbol(const char *symbol, void **result)
    {
        if (mq_resolve(symbol, result))
            return true;

        if (strstr(symbol, "curl_") == symbol)
        {
            *result = (void *)dlsym(lib_curl, symbol);
            return true;
        }

        if (strstr(symbol, "cg") == symbol)
        {
            void *res = (void *)dlsym(lib_cg_so, symbol);
            if (res)
            {
                *result = res;
                return true;
            }

            res = (void *)dlsym(lib_cgGL_so, symbol);
            if (res)
            {
                *result = res;
                return true;
            }
        }

        void *res = gl_resolve(symbol);
        if (res)
        {
            *result = res;
            return true;
        }

        return false;
    }

    // Skibidi rizz fix
    int __cdecl __mingw_vsscanf(const char *_Str, const char *Format, va_list argp)
    {
        return vsscanf(_Str, Format, argp);
    }

    int __cdecl __mingw_vsnprintf(char *_DstBuf, size_t _MaxCount, const char *_Format,
                                  va_list _ArgList)
    {
        return vsnprintf(_DstBuf, _MaxCount, _Format, _ArgList);
    }

    int __cdecl __mingw_vsprintf(char *a1, const char *a2, va_list a3)
    {
        return vsprintf(a1, a2, a3);
    }
};
