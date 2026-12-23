#include "../game/ov002_selection.h"

extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc64c(int a, int b, int c);
extern int func_ov002_021bc7e8(int a, int b, int c);
int func_ov002_022712b8(int player, int a, int b) {
    int sum = a + b;
    int i;
    unsigned short pair;
    int card;
    if (sum > 4) return 0;
    if (data_ov002_022cd220.flag1) {
        if (func_ov002_021bc7e8(data_ov002_022cd220.player, player, sum) == 0) return 0;
    } else {
        if (func_ov002_021bc64c(data_ov002_022cd220.player, player, sum) == 0) return 0;
    }
    if (data_ov002_022cd220.count == 0) {
        card = func_ov002_021b9dec(player, sum);
        switch (card) {
        case 0x13e5: case 0x13e7: return 0x800;
        default: return 0;
        }
    }
    for (i = 0; i < data_ov002_022cd220.count; i++) {
        pair = (unsigned char)player | ((unsigned char)sum << 8);
        if (pair == data_ov002_022cd220.list[i]) return 0;
    }
    if (func_ov002_021bc538(data_ov002_022cd220.player) == 0) {
        if ((data_ov002_022cd220.list[0] & 0xff) != data_ov002_022cd220.player ||
            func_ov002_021bc1a8(data_ov002_022cd220.list[0] & 0xff, (data_ov002_022cd220.list[0] >> 8) & 0xff) == 0) {
            if (player != data_ov002_022cd220.player || func_ov002_021bc1a8(player, sum) == 0) return 0;
        }
    }
    return 0x800;
}
