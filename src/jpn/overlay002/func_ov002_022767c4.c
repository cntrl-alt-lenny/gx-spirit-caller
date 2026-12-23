#include "../game/ov002_selection.h"

typedef struct { u32 low:8; u32 middle:8; u32 high:8; u32 rest:8; } Step;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 code:8; u32 top:2; char tail[16]; } Card;
typedef struct { u32 id:9; u32 player:1; u32 slot:4; u32 flag14:1; u32 flag15:1; u32 flag16:1; u32 flag17:1; u32 type:2; u32 rest:12; } Packet;
typedef union { Packet f; u32 value; } Message;
extern Step data_ov002_022cd238;
extern struct { char pad[0x480]; int count; char gap[0x150]; int value; } data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c2[];
extern struct { char pad[0xcec]; int index; char gap[0x1c]; int enabled; } data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern void func_ov002_021b1490(int a, int b, void *c, int n);
extern void func_ov002_02244efc(int a, u32 b);
extern int func_ov002_021e7328(void);
int func_ov002_022767c4(int a) {
    Message m;
    switch (data_ov002_022cd220.phase) {
    case 3:
        if (data_ov002_022ce1a8.count > 1) {
            data_ov002_022cd220.phase = 8;
            return 0;
        }
        if (((Card *)(data_ov002_022cf08c + (data_ov002_022cd220.player & 1) * 0x868 + 0x30))[data_ov002_022cd220.slot].id == 0) return 1;
        data_ov002_022cd220.part1 = 0;
        data_ov002_022cd220.part2 = 0;
        data_ov002_022cd238.low++;
        if (data_ov002_022d008c.enabled != 0 && data_ov002_022cd664[data_ov002_022d008c.index] == 2) {
            func_ov002_021b1490(0x16, -1, &data_ov002_022cd220, 0x1c);
            data_ov002_022cd220.flag0 = 0;
            data_ov002_022cd220.flag6 = 0;
            return 0;
        }
    case 4:
        data_ov002_022ce1a8.value = 0;
        m.f.player = data_ov002_022cd220.player;
        m.f.slot = data_ov002_022cd220.slot;
        m.f.id = (((Card *)(data_ov002_022cf08c + (m.f.player & 1) * 0x868 + 0x30))[m.f.slot].code * 2) + ((Card *)(data_ov002_022cf08c + (m.f.player & 1) * 0x868 + 0x30))[m.f.slot].bit;
        m.f.flag15 = *(u16 *)(data_ov002_022cf0c4 + (m.f.player & 1) * 0x868 + m.f.slot * 0x14) & 1;
        m.f.flag14 = *(u16 *)(data_ov002_022cf0c2 + (m.f.player & 1) * 0x868 + m.f.slot * 0x14) & 1;
        m.f.flag16 = (data_ov002_022cd220.flags & 0x10) > 0;
        m.f.flag17 = (data_ov002_022cd220.flags & 1) > 0;
        m.f.type = data_ov002_022cd220.distinct;
        func_ov002_02244efc((u16)a, m.value);
        data_ov002_022cd220.phase = 7;
    case 7:
        if (func_ov002_021e7328() == 0) data_ov002_022cd220.phase = 8;
        return 0;
    }
    return 1;
}
