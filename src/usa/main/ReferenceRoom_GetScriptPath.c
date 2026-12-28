#include <nitro/os_format.h>

typedef unsigned long long u64;
struct Table {
    int a[12];
};
struct Rng {
    u64 state;
    u64 mult;
    u64 add;
};
extern struct Table gReferenceRoomScriptNames;
extern struct Rng gRandom;
extern const char gKabayamaScriptPathFormat[];
extern const char gReferenceRoomScriptFormat[];

void ReferenceRoom_GetScriptPath(int script, char *path) {
    struct Table table = gReferenceRoomScriptNames;

    if (script == 14) {
        gRandom.state = gRandom.mult * gRandom.state + gRandom.add;
        OS_SPrintf(path, gKabayamaScriptPathFormat, table.a[script - 10],
            (unsigned int)(((u64)(unsigned int)(gRandom.state >> 32) * 3) >> 32) + 1);
    } else {
        OS_SPrintf(path, gReferenceRoomScriptFormat, table.a[script - 10]);
    }
}
