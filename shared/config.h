#pragma once
#include <toml.hpp>

struct Config {
    bool terminal;
    bool camera;
    bool terminalProxy;
    int serialDigits;
    bool fpsLimiter;
    
    bool bana;
    char accessCode[24];
    char chipId[36];

    bool input;
    bool inputBackground;
    bool inputPsHidApi;
    bool inputRawInput;

    bool touch;

    bool realBana;

    char networkMuchaHost[35];
    int networkMuchaPort;
    char networkBindInterfaceIp[16];

    bool resPatch;
    int resPatchWidth, resPatchHeight;
    
    void load();
    void save();
};

extern Config config;