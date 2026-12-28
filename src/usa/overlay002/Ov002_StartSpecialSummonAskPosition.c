#include "../game/ov002_summon.h"

extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags) {
    Ov002_StartSpecialSummon(player, card, faceUp, ASK_POSITION, sourceAndFlags);
}
