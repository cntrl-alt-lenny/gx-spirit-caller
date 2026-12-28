#include "ov002_core.h"

struct Self8028 {
    u16 f0;
    u16 b0    : 1;
    u16 idx5  : 5;
    u16 pad   : 10;
    u16 f4;
    u16 f6;
    u16 f8;
};

extern char gOv002_Duel_SlotCounter[];
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);

int Ov002_StartDarkRoomOfNightmare(struct Self8028 *self) {
    self->f8 = *(int *)(gOv002_Duel_SlotCounter + (self->b0 & 1) * 0x868 + self->idx5 * 0x14);
    Ov002_QueueSetSlotFlag(self->b0, self->idx5, 5, 0);
    Ov002_QueueSetSlotCounter(self->b0, self->idx5, 0);
    return 1;
}
