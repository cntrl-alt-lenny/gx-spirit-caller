#include "../game/ov002_duel.h"

extern int Ov002_FindInRemoved(u32 a, u32 b);
extern int Card_IsFusion(int unused0);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);

int Ov002_QueueMoveCopyRemovedToDeck(u32 arg0, u32 arg1) {
    u32 kind;
    u16 flag;
    u16 p2;
    if (Ov002_FindInRemoved(arg0, arg1) >= 0) {
        kind = Card_IsFusion(data_ov002_022cf08c.records[arg1].id) ? 0xc : 0xd;
        flag = arg0 & 1;
        p2 = (u16)(((kind << 27) >> 26) | flag);
        Ov002_QueueCommand(0x3f, (u16)(((arg1 << 22) >> 16) | (flag | 0x1e)),
            p2, 0);
        return 1;
    }
    return 0;
}
