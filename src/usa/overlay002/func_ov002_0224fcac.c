#include "ov002_core.h"

extern int data_ov002_022cf0a0[];
extern int func_0202e1e0(int id);
extern int func_0202b854(int id);
extern int func_ov002_021b9048(int id, int k);
extern int func_ov002_021c3304(int a, int b, int c);

struct Entry0224fd94 {
    unsigned id : 13;
    unsigned lo : 1;
    unsigned mid : 8;
    unsigned hi : 8;
    unsigned rest : 2;
};

void func_ov002_0224fcac(int player, int unused, int other) {
    unsigned int idx = 0;
    int id;
    struct Entry0224fd94 *row;
    char *base;
    if (*(unsigned int *)((char *)data_ov002_022cf0a0 + (player & 1) * 0x868) > idx) {
        row = (struct Entry0224fd94 *)((char *)data_ov002_022cf08c + (player & 1) * 0x868 + 0x418);
        base = (char *)data_ov002_022cf08c + (player & 1) * 0x868;
        do {
            id = row->id;
            if (func_0202e1e0(id) != 0 && func_0202b854(id) <= 4 && func_ov002_021b9048(id, 5) != 0
                && other != row->hi * 2 + row->lo && func_ov002_021c3304(player, player, idx) != 0) {
                func_ov002_02253370(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
