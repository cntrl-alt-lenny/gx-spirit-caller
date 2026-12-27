#include "../game/ov002_summon.h"

extern void Ov002_BeginSummonPlacement(void);

void Ov002_StartFlipSummon(int player, int slot) {
    Ov002Slot *monster;

    SUMMON.player = player;
    SUMMON.slot = slot;
    SUMMON.faceUp = 1;
    SUMMON.position = SUMMON_ATTACK;
    monster = &SLOT(player, slot);
    SUMMON.count = SUMMON.distinct = 0;
    SUMMON.copy = COPY(monster->card);
    SUMMON.card = monster->card.id;
    SUMMON.placementKind = PLACE_FLIP;
    SUMMON.flags = SUMMON_FLAG_0;
    SUMMON.savedCard = 0;
    Ov002_BeginSummonPlacement();
}
