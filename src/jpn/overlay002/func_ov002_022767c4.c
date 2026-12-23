#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

typedef struct { u32 low:8; u32 middle:8; u32 high:8; u32 rest:8; } Step;
typedef struct { u32 id:9; u32 player:1; u32 slot:4; u32 flag14:1; u32 flag15:1; u32 flag16:1; u32 flag17:1; u32 type:2; u32 rest:12; } Packet;
typedef union { Packet f; u32 value; } Message;
extern Step data_ov002_022cd238;
extern struct { char pad[0x480]; int count; char gap[0x150]; int value; } data_ov002_022ce1a8;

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
        if (data_ov002_022cf08c.players[data_ov002_022cd220.player & 1].slots[data_ov002_022cd220.slot].card.id == 0) return 1;
        data_ov002_022cd220.part1 = 0;
        data_ov002_022cd220.part2 = 0;
        data_ov002_022cd238.low++;
        if (data_ov002_022cf08c.linked != 0 && data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] == 2) {
            func_ov002_021b1490(0x16, -1, &data_ov002_022cd220, 0x1c);
            data_ov002_022cd220.flag0 = 0;
            data_ov002_022cd220.flag6 = 0;
            return 0;
        }
    case 4:
        data_ov002_022ce1a8.value = 0;
        m.f.player = data_ov002_022cd220.player;
        m.f.slot = data_ov002_022cd220.slot;
        m.f.id = (data_ov002_022cf08c.players[m.f.player & 1].slots[m.f.slot].card.index * 2) + data_ov002_022cf08c.players[m.f.player & 1].slots[m.f.slot].card.player;
        m.f.flag15 = data_ov002_022cf08c.players[m.f.player & 1].slots[m.f.slot].active & 1;
        m.f.flag14 = data_ov002_022cf08c.players[m.f.player & 1].slots[m.f.slot].value & 1;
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
