#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

void Ov002_StartSpecialSummon(
        int player, Ov002CardWord *card, int faceUp, int position, u32 sourceAndFlags) {
    int slot;

    slot = Ov002_FindFreeMonsterZoneUncapped(player);
    if (slot < 0) {
        return;
    }
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        faceUp = 1;
    }
    SUMMON.player = player;
    SUMMON.slot = slot;
    SUMMON.faceUp = faceUp;
    SUMMON.position = position;
    SUMMON.count = SUMMON.distinct = 0;
    SUMMON.card = card->id;
    SUMMON.copy = COPY_AT(card);
    SUMMON.placementKind = PLACE_SPECIAL;
    SUMMON.flags = (u16)sourceAndFlags | SPECIAL_SUMMON_FLAG;
    SUMMON.savedCard = sourceAndFlags >> 16;
    if ((u8)((u16)Ov002_FindCard(SUMMON.copy) >> 8) == GRAVE) {
        SUMMON.flags |= FROM_GRAVE;
    }
    if (Ov002_FindInHand(player, SUMMON.copy) >= 0) {
        Ov002_PayChainEnergyCost(player);
    }
    Ov002_BeginSummonPlacement();
}
