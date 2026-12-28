#include "../game/ov002_effect_steps.h"

extern u32 Card_GetAttribute(int id);
extern int Card_CanSpecialSummonByEffect(int a);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_SlotMatchesFusionRequirement(int requirement, int player, int slot);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);

/* The Fusion Monsters with the attribute of the effect's card for which the tributes on the field
 * meet all requirements but at most one. Opposing monsters must be face-up. */
void Ov002_ListCardsForSameAttributeTributeFusion(int player, int effectId, int unusedFilter) {
    int locations[2 * MONSTER_SLOTS];
    int requirements[3];
    int locationCount = 0;
    int side, slot;
    int met;
    Ov002CardWord *card;
    Ov002Player *row;
    unsigned int extraIndex;
    int id, i, k, materialCount;

    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_CanTribute(player, side, slot) != 0) {
                if (side == player || SLOT(side, slot).faceUp != 0) {
                    locations[locationCount++] = (u16)((u8)side | ((u8)slot << 8));
                }
            }
        }
    }
    extraIndex = 0;
    if (!(extraIndex < DUEL.players[player & 1].extraCount)) {
        return;
    }
    row = &DUEL.players[player & 1];
    card = row->extra;
    do {
        id = card->id;
        if (Card_CanSpecialSummonByEffect(id) != 0 && Card_AllowsFusionSummon(id) != 0 &&
                Ov002_CardHasAttribute(id, Card_GetAttribute(effectId)) != 0 &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
            materialCount = Ov002_GetFusionMaterialCount(id);
            met = 0;
            for (k = 0; k < materialCount; k++) {
                requirements[k] = Ov002_GetFusionMaterialRequirement(id, k);
            }
            for (i = 0; i < locationCount; i++) {
                for (k = 0; k < materialCount; k++) {
                    if (requirements[k] != 0 &&
                            Ov002_SlotMatchesFusionRequirement(requirements[k], (u8)locations[i],
                                    (u8)((u16)locations[i] >> 8)) != 0) {
                        requirements[k] = 0;
                        met++;
                        break;
                    }
                }
            }
            if (met + 1 >= materialCount) {
                Ov002_AddToCardList(player, EXTRA_DECK, extraIndex);
            }
        }
        extraIndex++;
        card++;
    } while (extraIndex < row->extraCount);
}
