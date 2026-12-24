#include <nitro/os_format.h>

typedef struct {
    int a;
    int b;
} Pair_02001b18;

extern Pair_02001b18 data_02102c24[];
extern char *data_020c3bf8[];
extern Pair_02001b18 data_020b45ec[];
extern void Text_FreeFonts(void);
extern int File_Load(char *buf, int a, int b);

void func_02001af8(int mask) {
    char buf[32];
    int i;
    int idx;
    int r;

    Text_FreeFonts();
    for (i = 0; i < 9; i++) {
        if ((mask >> i) & 1) {
            idx = 0;
            if (i >= 5) {
                idx = 1;
            }
            OS_SPrintf(buf, data_020c3bf8[idx], data_020b45ec[i].a);
            r = File_Load(buf, 4, 2);
            if (r != 0) {
                data_02102c24[i].a = r;
            }
        }
    }
}
