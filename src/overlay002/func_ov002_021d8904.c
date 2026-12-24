#include "ov002_core.h"

struct Ov002LevelWord {
    unsigned int id : 13;
    unsigned int half : 1;
    unsigned int : 8;
    unsigned int level : 8;
    unsigned int : 2;
};

extern void Ov002_SetSlotEffectsDisabled(int player, int idx, int flag);
extern void Ov002_QueueCommand(unsigned short packed, unsigned short a,
                               unsigned short b, unsigned short c);

void func_ov002_021d8904(int player, int idx, int value) {
    if (idx <= 10) {
        char *rowptr = data_ov002_022cf16c + (player & 1) * 0x868;
        struct Ov002LevelWord *w = (struct Ov002LevelWord *)((rowptr + 0x30) + idx * 0x14);
        int computed = w->half + (w->level << 1);
        if (value == computed) {
            Ov002_SetSlotEffectsDisabled(player, idx, 1);
        }
    }
    int packed = (player != 0) ? 0x8000 : 0;
    packed |= 0x43;
    Ov002_QueueCommand((u16)packed, (u16)idx, (u16)value, 0);
}
