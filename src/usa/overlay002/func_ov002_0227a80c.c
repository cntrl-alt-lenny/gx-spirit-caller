#include "../game/ov002_selection.h"

struct Record { u32 pad:13; u32 bit:1; u32 pad2:8; u32 value:8; u32 pad3:2; u32 rest[4]; };
struct Player { char pad[0x30]; struct Record records[105]; char tail[4]; };
struct Other { char pad[0x300]; u32 flags; };
extern struct Player data_ov002_022cf08c[];
extern int data_ov002_022cd664[];
extern struct Other data_ov002_022cd888;
extern void func_ov002_021e2c30(int arg0, int arg1, int arg2);
extern void func_ov002_021b1490(int a, int b, void *c, int n);
void func_ov002_0227a80c(void) {
    int i;
    data_ov002_022cd220.phase = 0;
    data_ov002_022cd220.part1 = 0;
    data_ov002_022cd220.part2 = 0;
    data_ov002_022cd220.part3 = 0;
    data_ov002_022cd220.flag6 = 1;
    data_ov002_022cd220.flag7 = 0;
    for (i = 0; i < data_ov002_022cd220.count; i++) {
        u16 id = data_ov002_022cd220.list[i];
        struct Record *r = &data_ov002_022cf08c[(u8)id & 1].records[(u8)(id >> 8)];
        data_ov002_022cd220.refs[i] = r->value * 2 + r->bit;
    }
    if (data_ov002_022cd220.active || (data_ov002_022cd220.flags & 4))
        func_ov002_021e2c30(((data_ov002_022cd220.flags & 0x10) > 0) ^ data_ov002_022cd220.player, 0x10, 1);
    if (data_ov002_022cd664[data_ov002_022cd220.player] == 2) {
        data_ov002_022cd220.flag7 = 1;
        func_ov002_021b1490(0x15, -1, &data_ov002_022cd220, 0x1c);
        data_ov002_022cd888.flags &= ~2;
    }
}
