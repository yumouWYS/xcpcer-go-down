#pragma once

#include "platform_pool.h"
#include "../platform/AC_platform/AC_platform.h"
#include "../platform/WA_platform/WA_platform.h"
#include "../platform/NULL_platform/NULL_platform.h"
#include "../platform/bounce_platform/bounce_platform.h"
#include "../platform/CE_platform/CE_platform.h"
#include "../platform/speed_platform/speed_platform.h"
#include "../platform/TLE_platform/TLE_platform.h"
#include "../platform/MLE_platform/MLE_platform.h"

class PlatformFactory {
public:
    static Platform* Create(int type, IMAGE& img, Map_Msg* map_msg, PlatformPool& pool) {
        switch (type) {
            case 0: return pool.Acquire<ACPlatform>(img, map_msg);
            case 1: return pool.Acquire<WAPlatform>(img, map_msg);
            case 2: return pool.Acquire<NULLPlatform>(img, map_msg);
            case 3: return pool.Acquire<speed_Platform>(img, map_msg);
            case 4: return pool.Acquire<bounce_Platform>(img, map_msg);
            case 5: return pool.Acquire<MLEPlatform>(img, map_msg);
            case 6: return pool.Acquire<TLEPlatform>(img, map_msg);
            case 7: return pool.Acquire<CEPlatform>(img, map_msg);
            default: return nullptr;
        }
    }
};
