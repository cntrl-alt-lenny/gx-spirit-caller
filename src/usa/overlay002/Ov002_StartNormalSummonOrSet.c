#include "../game/ov002_summon.h"

extern int Ov002_CountActiveCards(int id);
extern void Ov002_PayChainEnergyCost(int player);
extern void Ov002_BeginSummonPlacement(void);

void Ov002_StartNormalSummonOrSet(
        int player, int copy, int slot, int tributeCount, int summonFaceUp) {
    if (slot < 0) {
        return;
    }
    SUMMON.player = player;
    SUMMON.slot = slot;
    if (summonFaceUp != 0) {
        SUMMON.faceUp = 1;
        SUMMON.position = SUMMON_ATTACK;
    } else {
        SUMMON.faceUp = 0;
        SUMMON.position = SUMMON_DEFENCE;
    }
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        SUMMON.faceUp = 1;
    }
    if (tributeCount == 0) {
        SUMMON.count = 0;
        SUMMON.distinct = 0;
    }
    SUMMON.copy = copy;
    SUMMON.card = DUEL.records[copy].id;
    SUMMON.placementKind = PLACE_NORMAL_OR_SET;
    SUMMON.flags = 0;
    if (SUMMON.count != 0) {
        SUMMON.flags |= SUMMON_FLAG_0;
    }
    Ov002_PayChainEnergyCost(player);
    Ov002_BeginSummonPlacement();
}
