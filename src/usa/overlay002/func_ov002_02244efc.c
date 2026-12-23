#include "../game/ov002_duel.h"

struct State {
    char pad[0x5cc];
    int active;
    int count;
    volatile u32 index;
    int blocked;
    unsigned char first;
    char gap[0x1f];
    u32 value;
    char tail[0x80];
    int flag;
    int player;
    int ready;
    int last;
};
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern unsigned char data_ov002_022ce783[];
extern u32 data_ov002_022ce7a0[];
extern void func_ov002_021b1490(int a, int b, void *c, int n);
void func_ov002_02244efc(int a, u32 b) {
    u16 buf[3];
    if (data_ov002_022cf08c.linked != 0 && data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] == 2) {
        buf[0] = a;
        buf[1] = b;
        buf[2] = b >> 16;
        func_ov002_021b1490(9, -1, buf, 6);
        return;
    }
    if (data_ov002_022ce1a8.blocked != 0) return;
    if (data_ov002_022ce1a8.active != 0) {
        u32 i = data_ov002_022ce1a8.index + 1;
        if (i > 32) i = 32;
        data_ov002_022ce1a8.index = i;
        data_ov002_022ce783[i] = a;
        data_ov002_022ce7a0[data_ov002_022ce1a8.index] = b;
    } else {
        data_ov002_022ce1a8.index = 1;
        data_ov002_022ce1a8.count++;
        data_ov002_022ce1a8.first = a;
        data_ov002_022ce1a8.value = b;
    }
    data_ov002_022ce1a8.player = data_ov002_022cf08c.turnPlayer;
    data_ov002_022ce1a8.flag = 0;
    data_ov002_022ce1a8.ready = 1;
    data_ov002_022ce1a8.last = 0;
    if (a == 3 || a == 4 || a == 0x17)
        data_ov002_022ce1a8.player = 1 - data_ov002_022cf08c.turnPlayer;
}
