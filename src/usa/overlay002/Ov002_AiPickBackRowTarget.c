#include "../game/ov002_ai.h"

enum { ICON_FIELD = 2, ICON_EQUIP = 3, ICON_CONTINUOUS = 4 };

/* Slot flags 1 and 2: either one keeps a face-up card from being active, as in EFFECT_ACTIVE. */
#define NOT_YET_ACTIVE(flags) ((((flags) >> 1) | ((flags) >> 2)) & 1)

extern u32 Ov002_Random(u32 upperBound);
extern u32 Card_GetIcon(int id);

/* Picks one of the player's back row and field slots in the mask, or -1 without any. In order:
 * a Field, Equip or Continuous card that is not active yet, a face-up card with flags 1 and 2
 * clear, a card set this turn, any other face-down card, and last a slot at random. */
int Ov002_AiPickBackRowTarget(int player, u32 mask) {
    int candidates[FIELD_SLOT + 1];
    int i, shift, swap, slot;
    int count = 0;

    shift = (player << 4) + FIRST_BACK_ROW;
    for (i = FIRST_BACK_ROW; i <= FIELD_SLOT; i++) {
        if (mask & (1u << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    /* Shuffle first so equal choices do not favour a particular slot. */
    for (i = count - 1; i > 0; i--) {
        int random = Ov002_Random(i + 1);
        swap = candidates[i];
        candidates[i] = candidates[random];
        candidates[random] = swap;
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        if (NOT_YET_ACTIVE(DUEL.players[player & 1].slots[slot].flags)) {
            int icon = Card_GetIcon(DUEL.players[player & 1].slots[slot].card.id);
            switch (icon) {
            case ICON_FIELD:
            case ICON_EQUIP:
            case ICON_CONTINUOUS:
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        if (DUEL.players[player & 1].slots[slot].faceUp != 0) {
            if (!NOT_YET_ACTIVE(DUEL.players[player & 1].slots[slot].flags)) {
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
            if ((DUEL.players[player & 1].slots[slot].flags >> 20) & 1) { /* SLOT_SET_THIS_TURN */
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
            return slot;
        }
    }
    if (count <= 0) {
        return -1;
    }
    return candidates[Ov002_Random(count)];
}
