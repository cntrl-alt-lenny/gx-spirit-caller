#include "ov002_core.h"
#include "../game/ov002_effect.h"
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_CountActiveCards(int id);
extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);

int Ov002_ResolveDarknessApproaches(Ov002Effect *self) {
    int local;
    unsigned char byte0;
    int player, idx;
    char *row;

    if (self->effectNegated != 0) return 0;
    if (Ov002_CountActiveCards(0x135d) != 0) return 0;
    if (Ov002_IsTargetStillThere(self, 0, &local) == 0) {
        goto done;
    }
    byte0 = (unsigned char)local;
    player = byte0 & 1;
    idx = ((unsigned short)local >> 8) & 0xff;
    row = gOv002_Duel_SlotActive + player * 0x868;
    if (*(unsigned short *)(row + idx * 0x14) != 0) {
        Ov002_FlipCardByEffect(self, byte0, idx, 0);
    }
done:
    return 0;
}
