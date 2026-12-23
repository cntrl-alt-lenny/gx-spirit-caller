#include "../game/ov002_selection.h"

extern unsigned int func_0202b83c(int id);
extern int func_ov002_021b9dec(int player, int index);
extern int func_ov002_021c22cc(int player, int index);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc1a8(int player, int index);
extern int func_ov002_021c92ec(int a, int b, int bit);
int func_ov002_0227539c(int player, int a, int b) {
    int id;
    int wanted;
    int index = a + b;
    int i;
    if (index > 10) return 0;
    if (player != data_ov002_022cd220.player) return 0;
    id = func_ov002_021b9dec(player, index);
    if (id == 0) return 0;
    if (func_ov002_021c22cc(player, index) == 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        switch (data_ov002_022cd220.card) {
        case 0x196b: wanted = 0x18bf; break;
        case 0x196c: wanted = 0x18c0; break;
        case 0x196d: wanted = 0x18c1; break;
        case 0x196e: wanted = 0x18c2; break;
        }
        if (id == wanted) {
            for (i = 0; i <= 4; i++) {
                if (i != index && func_ov002_021c92ec(player, i, func_0202b83c(data_ov002_022cd220.card)) != 0) {
                    if (func_ov002_021bc538(player) != 0 || func_ov002_021bc1a8(player, index) != 0 || func_ov002_021bc1a8(player, i) != 0) return 0x800;
                }
            }
        }
    } else {
        if (data_ov002_022cd220.list[0] != (u16)((unsigned char)player | ((unsigned char)index << 8))) {
            if (func_ov002_021c92ec(player, index, func_0202b83c(data_ov002_022cd220.card)) != 0) {
                if (func_ov002_021bc538(player) != 0 || func_ov002_021bc1a8(player, index) != 0 || func_ov002_021bc1a8(player, (unsigned char)(data_ov002_022cd220.list[0] >> 8)) != 0) return 0x800;
            }
        }
    }
    return 0;
}

