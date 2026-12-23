#include "../game/ov002_duel.h"

struct State { char pad[0x494]; u32 start; u16 entries[128]; char gap[0x114]; u32 count; };

extern struct State data_ov002_022ce1a8;
extern int func_ov002_021b9dec(int, int);
extern int func_ov002_021bc1a8(int, int);
extern int func_ov002_021bc5e4(int arg0);
extern int func_ov002_021bd630(int, int);
extern int func_ov002_021bd77c(int a, int b);
extern int func_ov002_021c1c48(int a, int b, int c);
extern int func_ov002_0223b4dc(int arg0, int arg1);
extern int func_ov002_0223b5fc(int arg0, int arg1, int arg2);
int func_ov002_0223b774(int a, int b, int c)
{
    int key;
    int pos = b + c;
    int id;
    int i;
    u32 start;
    u32 count;
    Ov002CardWord *p;
    if (pos <= 4) {
        if (func_ov002_021b9dec(a, pos) == 0) return 0;
        p = &data_ov002_022cf08c.players[a & 1].slots[0].card;
        p = (Ov002CardWord *)((char *)p + pos * 0x14);
        key = p->index * 2 + p->player;
        if (func_ov002_021bd630(a, pos) != 0) return 0;
        if (func_ov002_0223b5fc(a, pos, 0) == 0) return 0;
        if (func_ov002_021c1c48(a, pos, 0) != 0) return 0;
    } else if (b == 11) {
        p = data_ov002_022cf08c.players[a & 1].hand;
        p += c;
        id = p->id;
        key = p->index * 2 + p->player;
        if (func_ov002_021bd77c(id, key) != 0) return 0;
        if (func_ov002_0223b4dc(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    count = data_ov002_022ce1a8.count;
    i = 0;
    if (i < count) {
        start = data_ov002_022ce1a8.start;
        do {
        if (key == data_ov002_022ce1a8.entries[(start + i) & 0x7f]) return 0;
            i++;
        } while (i < count);
    }
    if (func_ov002_021bc5e4(a) < 0 && data_ov002_022ce1a8.count == 0) {
        if (pos > 4) return 0;
        if (func_ov002_021bc1a8(a, pos) == 0) return 0;
    }
    return 0x800;
}
