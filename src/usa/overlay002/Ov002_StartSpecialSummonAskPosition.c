#include "../game/ov002_summon.h"

void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags) {
    Ov002_StartSpecialSummon(player, card, faceUp, ASK_POSITION, sourceAndFlags);
}
