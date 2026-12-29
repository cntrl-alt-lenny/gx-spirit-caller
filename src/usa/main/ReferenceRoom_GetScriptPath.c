#include "../game/scene_random.h"
#include "../game/data_strings.h"

#include <nitro/os_format.h>

#include "../game/script_names.h"

typedef unsigned long long u64;

void ReferenceRoom_GetScriptPath(int script, char *path) {
    ReferenceRoomNames table = gReferenceRoomScriptNames;

    if (script == 14) {
        gRandom.seed = gRandom.multiplier * gRandom.seed + gRandom.increment;
        OS_SPrintf(path, gKabayamaScriptPathFormat, table.a[script - 10],
            (unsigned int)(((u64)(unsigned int)(gRandom.seed >> 32) * 3) >> 32) + 1);
    } else {
        OS_SPrintf(path, gReferenceRoomScriptFormat, table.a[script - 10]);
    }
}
