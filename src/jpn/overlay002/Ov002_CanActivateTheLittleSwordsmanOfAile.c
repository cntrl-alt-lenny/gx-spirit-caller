#include "../game/ov002_effect.h"

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);

int Ov002_CanActivateTheLittleSwordsmanOfAile(Ov002Effect *self) {
    unsigned int b0 = self->player;
    return Ov002_CountTributableMonstersExcept(
               b0,
               (unsigned short)((unsigned char)b0 |
                                ((unsigned char)self->slot << 8))) > 0;
}
