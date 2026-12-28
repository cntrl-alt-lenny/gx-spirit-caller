#include "../game/ov002_battle.h"
#include "../game/ov002_fusion_effect.h"

extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);

/* Selection filter: allow a monster on the field or a hand card that still fits as Fusion Material
 * and is not chosen yet. With no free monster zone, the first material must free a usable one. */
int Ov002_GetHandOrFieldFusionAction(int player, int area, int index) {
    int copy;
    int slot = area + index;
    int id;
    int i;
    u32 start;
    u32 chosenCount;
    Ov002CardWord *card;

    if (slot <= LAST_MONSTER_SLOT) {
        if (Ov002_GetSlotCardId(player, slot) == 0) {
            return 0;
        }
        card = &SLOT(player, slot).card;
        copy = COPY_AT(card);
        if (Ov002_IsSlotProhibited(player, slot) != 0) {
            return 0;
        }
        if (Ov002_MatchFusionMaterialSlot(player, slot, 0) == 0) {
            return 0;
        }
        if (Ov002_IsUnaffectedBySpell(player, slot, 0) != 0) {
            return 0;
        }
    } else if (area == HAND) {
        card = &DUEL.players[player & 1].hand[index];
        id = card->id;
        copy = COPY_AT(card);
        if (Ov002_IsCardProhibited(id, copy) != 0) {
            return 0;
        }
        if (Ov002_MatchFusionMaterialCard(id, 0) == 0) {
            return 0;
        }
    } else {
        return 0;
    }
    chosenCount = FUSION.index;
    i = 0;
    if (i < chosenCount) {
        start = FUSION.start;
        do {
            if (copy == FUSION.copies[(start + i) & 0x7f]) {
                return 0;
            }
            i++;
        } while (i < chosenCount);
    }
    if (Ov002_FindFreeMonsterZone(player) < 0 && FUSION.index == 0) {
        if (slot > LAST_MONSTER_SLOT) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return PICK_TARGET_MASK;
}
