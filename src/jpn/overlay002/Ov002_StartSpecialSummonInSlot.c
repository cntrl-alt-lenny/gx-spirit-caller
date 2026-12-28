#include "../game/ov002_summon.h"

extern int Ov002_FindInHand(u32 player, u32 copy);
extern void Ov002_PayChainEnergyCost(int player);
extern void Ov002_BeginSummonPlacement(void);

void Ov002_StartSpecialSummonInSlot(
        int player, int copy, int slot, int position, int tributeCount) {
    u32 id;

    if (slot < 0) {
        return;
    }
    SUMMON.player = player;
    SUMMON.slot = slot;
    SUMMON.faceUp = 1;
    SUMMON.position = position;
    if (tributeCount == 0) {
        SUMMON.distinct = 0;
        SUMMON.count = 0;
    }
    SUMMON.copy = copy;
    SUMMON.card = DUEL.records[copy].id;
    SUMMON.placementKind = PLACE_SELECTED_SPECIAL;
    id = SUMMON.card;
    SUMMON.savedCard = id;
    SUMMON.flags = SPECIAL_SUMMON_FLAG;
    SUMMON.flags |= SUMMON_FLAG_0;
    if (id == LAVA_GOLEM || id == 0x1a92) {
        SUMMON.flags |= OPPOSING_SIDE;
    }
    if (Ov002_FindInHand(player, copy) >= 0) {
        Ov002_PayChainEnergyCost(player);
    }
    Ov002_BeginSummonPlacement();
}
