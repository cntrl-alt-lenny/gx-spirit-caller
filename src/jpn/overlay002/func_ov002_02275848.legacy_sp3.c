#include "../game/ov002_selection.h"

typedef struct { unsigned int id : 13; } Slot;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern unsigned int func_0202b86c(int id);
extern unsigned int func_0202b824(int id);
extern int func_ov002_021c22cc(int player, int index);

int func_ov002_02275848(int a0, int a1, int a2) {
    int idx = a1 + a2;
    int side;
    int off;
    int id;
    if (a0 != data_ov002_022cd220.player) return 0;
    if (idx < 5) return 0;
    if (idx > 10) return 0;
    side = (a0 & 1) * 0x868;
    off = idx * 20;
    id = ((Slot *)(data_ov002_022cf08c + side + 0x30 + off))->id;
    if (id == 0) return 0;
    if (*(unsigned short *)(off + (data_ov002_022cf0c4 + side)) == 0) return 0;
    if (func_0202b86c(id) != 4) return 0;
    if (func_0202b824(id) != 0x16) return 0;
    if (func_ov002_021c22cc(a0, idx) != 0) return 0x800;
    return 0;
}

