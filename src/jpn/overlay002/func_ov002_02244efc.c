typedef unsigned int u32;
typedef unsigned short u16;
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
struct Global {
    char pad[0xcec];
    int player;
    char gap[0x1c];
    int enabled;
};
extern struct State data_ov002_022ce1a8;
extern struct Global data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern unsigned char data_ov002_022ce783[];
extern u32 data_ov002_022ce7a0[];
extern void func_ov002_021b1490(int a, int b, void *c, int n);
void func_ov002_02244efc(int a, u32 b) {
    u16 buf[3];
    if (data_ov002_022d008c.enabled != 0 && data_ov002_022cd664[data_ov002_022d008c.player] == 2) {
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
    data_ov002_022ce1a8.player = data_ov002_022d008c.player;
    data_ov002_022ce1a8.flag = 0;
    data_ov002_022ce1a8.ready = 1;
    data_ov002_022ce1a8.last = 0;
    if (a == 3 || a == 4 || a == 0x17)
        data_ov002_022ce1a8.player = 1 - data_ov002_022d008c.player;
}

