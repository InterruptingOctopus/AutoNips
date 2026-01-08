#pragma once
#include "SimpleIni.h"

struct Config {
    static inline float fForwardOffset = 5.0f;
    static inline float fUpOffset = 2.0f;
    static inline bool bEnabled = true;

    static void Load() {
        CSimpleIniA ini;
        ini.SetUnicode();
        // Standard path for SKSE plugins
        ini.LoadFile(L"Data\\SKSE\\Plugins\\AutoNips.ini");

        bEnabled = ini.GetBoolValue("General", "bEnabled", true);
        fForwardOffset = (float)ini.GetDoubleValue("Offsets", "fForwardOffset", 5.0);
        fUpOffset = (float)ini.GetDoubleValue("Offsets", "fUpOffset", 2.0);
    }
};