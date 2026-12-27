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
extern struct Table data_020b5ab8;
extern struct Rng data_02102c64;
extern const char data_020c5ca8[];
extern const char data_020c5cc8[];

void ReferenceRoom_GetScriptPath(int script, char *path) {
    struct Table table = data_020b5ab8;

    if (script == 14) {
        data_02102c64.state = data_02102c64.mult * data_02102c64.state + data_02102c64.add;
        OS_SPrintf(path, data_020c5ca8, table.a[script - 10],
            (unsigned int)(((u64)(unsigned int)(data_02102c64.state >> 32) * 3) >> 32) + 1);
    } else {
        OS_SPrintf(path, data_020c5cc8, table.a[script - 10]);
    }
}
