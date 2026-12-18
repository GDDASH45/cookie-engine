#include <cstdio>

#include "ckengine.h"
#include "ckphysics.h"
#include "internal.h"

namespace ckengine
{
    bool initialized = false;
}

extern "C" {

int ckengine_init(void)
{
    if (ckengine::initialized)
        return 0;

    if (ckphysics_init() != 0)
        return -1;

    ckengine::initialized = true;

    std::puts("Cookie Engine: Initializing...");

    return 0;
}

void ckengine_shutdown(void)
{
    if (!ckengine::initialized)
        return;

    std::puts("Cookie Engine: Shutting down...");

    ckphysics_shutdown();
    ckengine::initialized = false;
}

const char *ckengine_get_version(void)
{
    return CKENGINE_VERSION;
}

}
