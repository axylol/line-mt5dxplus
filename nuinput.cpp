#include "nuinput.h"
#include <unordered_map>
#include <string.h>

int jmp_alin_init()
{
    return 0;
}

void jmp_alin_term()
{
}

int jmp_alin_pad(int a1, void *a2)
{
    return 0;
}

int jmp_alin_keyboard(int a1, void *a2)
{
    return 0;
}

int jmp_alin_mouse(int a1, void *a2)
{
    return 0;
}

std::unordered_map<const char *, void *> INPUT_FUNC_STUBS = {
    {"alin_init", (void *)jmp_alin_init},
    {"alin_term", (void *)jmp_alin_term},
    {"alin_pad", (void *)jmp_alin_pad},
    {"alin_keyboard", (void *)jmp_alin_keyboard},
    {"alin_mouse", (void *)jmp_alin_mouse}};

#define NUINPUT_DL_ID 521312

bool nuinput_dlopen(const char *lib_name, void **result)
{
    if (strcmp(lib_name, "./alin.dll") == 0)
    {
        *result = (void *)NUINPUT_DL_ID;
        return true;
    }
    return false;
}
bool nuinput_dlsym(void *handle, const char *symbol, void **result)
{
    if ((int)handle != NUINPUT_DL_ID)
        return false;
    for (auto &it : INPUT_FUNC_STUBS)
    {
        if (strcmp(it.first, symbol) == 0)
        {
            *result = it.second;
            return true;
        }
    }
    *result = NULL;
    return true;
}