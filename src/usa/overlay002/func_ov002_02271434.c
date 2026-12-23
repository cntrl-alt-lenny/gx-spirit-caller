#include "../game/ov002_selection.h"

extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc7e8(int self, int player, int slot);
int func_ov002_02271434(int player, int a, int b) {
    int sum = a + b;
    int i;
    unsigned short pair;
    if (sum > 4) return 0;
    if (player != 1 - data_ov002_022cd220.player) return 0;
    if (func_ov002_021bc7e8(player, player, sum) == 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        if (func_ov002_021bc538(1 - data_ov002_022cd220.player) == 0) {
            if (func_ov002_021bc1a8(player, sum) == 0) return 0;
        }
    } else {
        for (i = 0; i < data_ov002_022cd220.count; i++) {
            pair = (unsigned char)player | ((unsigned char)sum << 8);
            if (pair == data_ov002_022cd220.list[i]) return 0;
        }
    }
    return 0x800;
}
