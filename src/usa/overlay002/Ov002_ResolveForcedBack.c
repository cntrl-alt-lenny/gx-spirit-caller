#include "game/ov002_areas.h"

extern void func_ov002_021d8814(int player, int area, int copy);
extern int Ov002_MoveSlotsByEffect(void *self, unsigned int mask, int kind, int flags);

struct Self0 {
    char _pad[0x14];
    unsigned int f14lo9 : 9;
    unsigned int bit9 : 1;
    unsigned int f14mid4 : 4;
    unsigned int : 18;
};

int Ov002_ResolveForcedBack(struct Self0 *self) {
    func_ov002_021d8814(self->bit9, self->f14mid4, self->f14lo9);
    {
        unsigned int mask = 1u << (self->bit9 * 16 + self->f14mid4);
        Ov002_MoveSlotsByEffect(self, mask, HAND, 8);
    }
    return 0;
}
