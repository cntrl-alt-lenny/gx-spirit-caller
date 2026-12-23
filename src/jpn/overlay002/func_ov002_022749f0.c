#include "../game/ov002_selection.h"

struct S_ce288 {
    char _pad[0x6a4];
    int count;
    char _pad2[0x6b4 - 0x6a8];
    int list[1];
};
extern struct S_ce288 data_ov002_022ce1a8;

extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021bd630(int a, int b);
extern int func_ov002_021bc538(int a);
extern int func_ov002_021bc1a8(int a, int b);

int func_ov002_022749f0(int a, int b, int c) {
    int r4;
    int i;
    int n = b + c;
    if (n > 10) return 0;
    if (a != data_ov002_022cd220.player) return 0;
    r4 = func_ov002_021b9dec(a, n);
    if (r4 == 0) return 0;
    if (func_ov002_021bd630(a, n) != 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        if (func_ov002_021bc538(data_ov002_022cd220.player) == 0) {
            if (func_ov002_021bc1a8(a, n) == 0) return 0;
        }
    }
    for (i = 0; i < data_ov002_022ce1a8.count; i++) {
        if (r4 == data_ov002_022ce1a8.list[i]) return 0x800;
    }
    return 0;
}
