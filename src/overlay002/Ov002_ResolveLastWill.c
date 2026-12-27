#include "game/ov002_areas.h"
#include "ov002_core.h"

struct Self {
    u16 f0;
    u16 b0     : 1;
    u16 _pad1  : 5;
    u16 kind   : 6;
    u16 f12_13 : 2;
    u16 _pad2  : 2;
};

extern void Ov002_AddPlayerEffect(unsigned int player, unsigned short f0, unsigned int k,
        unsigned int z);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueRemoveSlotEffect(unsigned int player, unsigned int slot,
        unsigned short effect, unsigned int all);
extern int Ov002_ResolveSummonFilteredDeckChoice(void *effect, int arg1);

int Ov002_ResolveLastWill(struct Self *self, int arg1) {
    u16 f2 = *(u16 *)((char *)self + 2);
    unsigned int f12_13 = ((unsigned)(f2 << 18)) >> 30;

    if (f12_13 != 2 || ((unsigned)(f2 << 20)) >> 26 == 0x23) {
        Ov002_AddPlayerEffect(self->b0, self->f0, 1, 0);
        Ov002_ShowPrompt(self->b0, 0xa2);
        return 0;
    }

    if (CE288->f_5a8 == 0x80) {
        unsigned int b0 = ((unsigned)(f2 << 31)) >> 31;
        Ov002_QueueRemoveSlotEffect(b0, PLAYER_EFFECTS, self->f0, 0);
    }
    return Ov002_ResolveSummonFilteredDeckChoice(self, arg1);
}
