#include "../game/ov002_summon.h"
#include "game/ov002_effect_cards.h"

typedef struct {
    int ids[3];
} MaterialIds;

extern MaterialIds gOv002_ValkyrionMaterialIds;

extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);

/* Each of the three cards must be in the hand or able to be Tributed, on either side (face up on the
 * other one). Only a zone that opens on the player's own side adds room. */
int Ov002_CanSummonValkyrionTheMagnaWarrior(int player) {
    int freeZones = Ov002_CountFreeMonsterZones(player);
    MaterialIds materials = gOv002_ValkyrionMaterialIds;
    int found;
    int opponent;
    int slot;
    u8 *cursor;
    int id;
    int opposingSlot;
    int i;
    int offset;

    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    opponent = 1 - player;
    offset = (opponent & 1) * sizeof(Ov002Player);
    for (i = 0; i < 3; i++) {
        id = materials.ids[i];
        found = 0;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (id == Ov002_GetSlotCardId(player, slot) && Ov002_CanTribute(player, player, slot)) {
                found = 1;
                if (Ov002_IsZoneUsable(player, slot)) {
                    freeZones++;
                }
            }
        }
        cursor = (u8 *)&DUEL + offset;
        for (opposingSlot = 0; opposingSlot <= LAST_MONSTER_SLOT;
                cursor += sizeof(Ov002Slot), opposingSlot++) {
            if (id == Ov002_GetSlotCardId(opponent, opposingSlot) &&
                    Ov002_CanTribute(player, opponent, opposingSlot) &&
                    ((Ov002Slot *)(cursor + 0x30))->faceUp) {
                found = 1;
                break;
            }
        }
        if (!(found | Ov002_CountInHand(player, (u16)id))) {
            return 0;
        }
    }
    return freeZones != 0;
}
