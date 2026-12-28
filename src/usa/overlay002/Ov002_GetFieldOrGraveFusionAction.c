#include "../game/ov002_battle.h"

/* The part of the chain workspace that this filter reads. */
extern struct {
    char pad0[0x48c];
    u16 *effect;                /* its first halfword is the card id */
    u32 pendingCount;
    unsigned int copyStart;
    u16 copies[0x80];           /* ring of the copies already chosen */
    char pad598[0x114];
    unsigned int chosenCount;
} gOv002_Chain;
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_MatchFusionMaterialSlot(int player, int slot, int use);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int Ov002_CanRemoveSlotFromPlay(int player, int slot, int unusedCardId);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_MatchFusionMaterialCard(int cardId, int use);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_IsZoneUsable(int player, int slot);

/* Selection filter: a monster on the field or a card in the Grave that can be the next fusion
 * material. */
int Ov002_GetFieldOrGraveFusionAction(int player, int area, int index) {
    int copy;
    int slot;
    Ov002CardWord *card;
    int id;
    int i;
    unsigned int start;
    unsigned int count;
    slot = area + index;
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
        if (Ov002_CanRemoveSlotFromPlay(player, slot, *gOv002_Chain.effect) == 0) {
            return 0;
        }
    } else if (area == GRAVE) {
        card = &DUEL.players[player & 1].grave[index];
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
    count = gOv002_Chain.chosenCount;
    i = 0;
    if (i < count) {
        start = gOv002_Chain.copyStart;
        do {
            if (copy == gOv002_Chain.copies[(start + i) & 0x7f]) {
                return 0;
            }
            i++;
        } while (i < count);
    }
    if (Ov002_FindFreeMonsterZone(player) < 0 && gOv002_Chain.chosenCount == 0) {
        if (slot > LAST_MONSTER_SLOT) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return PICK_TARGET_MASK;
}
