#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern unsigned short Ov002_GetTargetSlot(struct Ov002Effect *effect, int index);
extern int Ov002_GetTargetCopy(struct Ov002Effect *effect, int index);

int Ov002_CanActivateBigBurn(Ov002Effect *self, Ov002Effect *other) {
    int i;
    if (!other)
        return 0;
    if (1 - self->player != (other->player ^ other->swapPlayer))
        return 0;
    for (i = 0; i < other->targetCount; i++) {
        /* The original cuts the returned u16 to 16 bits again; going through a u32 keeps that. */
        unsigned int location = Ov002_GetTargetSlot(other, i);

        if (((((unsigned short)location) >> 8) & 0xff) == 0xe) {
            if (Card_IsMonster(gOv002_Duel.records[Ov002_GetTargetCopy(other, i)].id) != 0)
                return 1;
        }
    }
    return 0;
}
