#include "ov002_core.h"

extern int Ov002_DrawCards(int player, int count);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

struct SelfF4Bit2 { u16 pad:2; u16 bit2:1; u16 rest:13; };

int Ov002_ResolveRecklessGreed(struct Ov002Self *self) {
    struct SelfF4Bit2 *f4bits = (struct SelfF4Bit2 *)((char *)self + 4);
    if (f4bits->bit2 != 0) return 0;
    if (Ov002_DrawCards(self->b0, 2) != 0) {
        int match = (D016C->f_cec == self->b0) ? 1 : 0;
        unsigned char tmp = (unsigned char)(match + 3);
        u16 packed = (tmp << 4) | 1;
        Ov002_AddPlayerEffect(self->b0, self->f0, packed, 0);
    }
    return 0;
}
