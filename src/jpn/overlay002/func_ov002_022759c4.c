#include "../game/ov002_selection.h"

typedef struct { unsigned int id : 13; } Slot;
extern char data_ov002_022cf08c[];
extern int func_ov002_021bc5ac(int self);
extern int func_ov002_021bc1a8(int player, int idx);
extern int func_ov002_02275770(int a0, int a1, int a2);
extern int func_ov002_02275848(int a0, int a1, int a2);
extern int func_ov002_02275924(int player, int arg1, int arg2);

int func_ov002_022759c4(int player, int arg1, int arg2) {
    int idx = arg1 + arg2;
    int i;
    unsigned short key;
    if (idx > 10) return 0;
    if (((Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + idx * 20 + 0x30))->id == 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        if (func_ov002_021bc5ac(player) == 0) {
            if (player != data_ov002_022cd220.player) return 0;
            if (idx > 4) return 0;
            if (func_ov002_021bc1a8(player, idx) == 0) return 0;
        }
    } else {

        for (i = 0; i < data_ov002_022cd220.count; i++) {
            key = (unsigned char)player | ((unsigned char)idx << 8);
            if (key == data_ov002_022cd220.list[i]) return 0;
        }
    }
    switch (data_ov002_022cd220.card) {
    case 0x19a3: return func_ov002_02275770(player, arg1, arg2);
    case 0x19a4: return func_ov002_02275848(player, arg1, arg2);
    case 0x19c8: return func_ov002_02275924(player, arg1, arg2);
    default: return 0;
    }
}


