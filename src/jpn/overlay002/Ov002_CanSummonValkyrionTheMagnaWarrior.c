#include "../game/ov002_summon.h"

typedef struct {
    int values[3];
} Ids;
extern Ids data_ov002_022c84dc;
enum { MASK_OF_RESTRICT = 0x13f2 };

extern int Ov002_CountInHand(int, int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_IsZoneUsable(int side, int slot);

/* Each required ID must be present. Only a usable zone on our side adds space. */
int Ov002_CanSummonValkyrionTheMagnaWarrior(int player) {
    int availableZones = Ov002_CountFreeMonsterZones(player);
    Ids required = data_ov002_022c84dc;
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
        id = required.values[i];
        found = 0;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (id == Ov002_GetSlotCardId(player, slot) && Ov002_CanTribute(player, player, slot)) {
                found = 1;
                if (Ov002_IsZoneUsable(player, slot)) {
                    availableZones++;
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
    return availableZones != 0;
}
