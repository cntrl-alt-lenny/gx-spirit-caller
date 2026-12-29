#include "../game/data_strings.h"

#include <nitro/os_format.h>

#include "../game/script_names.h"

typedef unsigned long long u64;
struct Rng {
    u64 state;
    u64 mult;
    u64 add;
};
extern struct Rng gRandom;

void ReferenceRoom_GetScriptPath(int script, char *path) {
    ReferenceRoomNames table = gReferenceRoomScriptNames;

    if (script == 14) {
        gRandom.state = gRandom.mult * gRandom.state + gRandom.add;
        OS_SPrintf(path, gKabayamaScriptPathFormat, table.a[script - 10],
            (unsigned int)(((u64)(unsigned int)(gRandom.state >> 32) * 3) >> 32) + 1);
    } else {
        OS_SPrintf(path, gReferenceRoomScriptFormat, table.a[script - 10]);
    }
}
