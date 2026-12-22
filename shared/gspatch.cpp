#include "gspatch.h"
#include <toml.hpp>
#include <dlfcn.h>

void *(__cdecl *PatchAddresses)(uintptr_t*, size_t);

bool gspatch(std::vector<uintptr_t> addresses)
{
    void *gsp = dlopen("gspatch.dll", RTLD_NOW);
    if (!gsp){
        printf("Error loading gspatch.dll\n");
        return false;
    }

    void* patchAddresses = dlsym(gsp, "PatchAddresses");
    if (!patchAddresses){
        printf("Function PatchAddresses not found in gspatch.dll\n");
        return false;
    }
    *(void **)&PatchAddresses = patchAddresses;

    PatchAddresses(addresses.data(), addresses.size());

    return true;
}

bool gspatch_from_file(std::string path)
{
    toml::table data;
    try
    {
        data = toml::parse_file(path);
    }
    catch (const toml::parse_error &err)
    {
        printf("Error reading gspatch file %s: %s\n", path.c_str(), err.what());
        return false;
    }

    std::vector<uintptr_t> addresses = {};

    if (data["addresses"].is_array())
    {
        auto dataAddresses = *data["addresses"].as_array();
        for (size_t i = 0; i < dataAddresses.size(); i++)
        {
            if (dataAddresses[i].is_string())
            {
                // maybe add a try catch
                addresses.push_back(std::strtoull(dataAddresses[i].as_string()->get().c_str(), NULL, 0));
            }
        }
    }

    return gspatch(addresses);
}