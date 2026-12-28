#include "../game/ov002_summon.h"

extern int Ov002_FindFreeMonsterZoneUncapped(int player);
extern int Ov002_CountActiveCards(int id);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_PayChainEnergyCost(int player);
extern void Ov002_BeginSummonPlacement(void);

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
