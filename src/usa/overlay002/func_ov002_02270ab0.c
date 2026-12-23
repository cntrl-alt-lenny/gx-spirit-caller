#include "../game/ov002_selection.h"

struct Slot { unsigned int id:13; unsigned int rest:19; char pad[16]; };
extern char data_ov002_022cf08c[];
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_022706c8(int a, int b, int c);
int func_ov002_02270ab0(int player, int a, int b) {
    int sum = a + b;
    int i;
    unsigned short key;
    if (sum > 4) return 0;
    if (((struct Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30))[sum].id == 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        if (func_ov002_021bc538(data_ov002_022cd220.player) == 0) {
            if (player != data_ov002_022cd220.player) return 0;
            if (func_ov002_021bc1a8(player, sum) == 0) return 0;
        }
    } else {

        for (i = 0; i < data_ov002_022cd220.count; i++) {
            key = (unsigned char)player | ((unsigned char)sum << 8);
            if (key == data_ov002_022cd220.list[i]) return 0;
        }
    }
    return func_ov002_022706c8(player, a, b);
}

