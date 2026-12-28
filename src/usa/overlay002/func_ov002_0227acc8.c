#include "../game/ov002_summon.h"

extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags) {
    Ov002_StartSpecialSummon(player, card, faceUp, ASK_POSITION, sourceAndFlags);
}
