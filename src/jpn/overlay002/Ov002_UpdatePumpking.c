#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_CountFaceUpCards(int cardId);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

/* For each face-up Pumpking (flag bits 1 and 2 clear). With a face-up Castle of Dark Illusions it
 * gets flag 5, and in its controller's Standby Phase counts up to four turns, with one more effect
 * for each. Flag 6 stops the flag and the effect, skip only the effect. Without the castle flag,
 * effects and counter are cleared. standbyPlayer is -1 outside the Standby Phase. */
void Ov002_UpdatePumpking(int standbyPlayer, int skip) {
    int player, slot, enabled;
    char *cursor;
    Ov002Slot *entry;

    for (player = 0; player < 2; player++) {
        cursor = ROW_BYTES(player);
        entry = &CURSOR_SLOT(cursor);
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (Ov002_GetSlotCardId(player, slot) == PUMPKING_THE_KING_OF_GHOSTS &&
                    CURSOR_SLOT(cursor).faceUp != 0 &&
                    (((CURSOR_SLOT(cursor).flags >> 1) | (CURSOR_SLOT(cursor).flags >> 2)) & 1) ==
                            0) {
                if (Ov002_CountFaceUpCards(CASTLE_OF_DARK_ILLUSIONS) != 0) {
                    enabled = ((CURSOR_SLOT(cursor).flags >> 6) & 1) == 0;
                    if (enabled && ((CURSOR_SLOT(cursor).flags >> 5) & 1) == 0) {
                        Ov002_QueueCardActivation(player, slot, COPY(entry->card));
                        Ov002_QueueSetSlotFlag(player, slot, 5, 1);
                    }
                    if (player == standbyPlayer &&
                            Ov002_GetSlotCounterBelowLimit(player, slot) < 4) {
                        Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        if (enabled && skip == 0) {
                            Ov002_QueueCardActivation(player, slot, COPY(entry->card));
                            Ov002_QueueAddSlotEffect(
                                    player, slot, PUMPKING_THE_KING_OF_GHOSTS, 3, 0);
                        }
                    }
                } else {
                    Ov002_QueueSetSlotFlag(player, slot, 5, 0);
                    Ov002_QueueRemoveSlotEffect(player, slot, PUMPKING_THE_KING_OF_GHOSTS, 1);
                    Ov002_QueueIncrementOrResetSlotCounter(player, slot, 0);
                }
            }
            cursor = cursor + sizeof(Ov002Slot);
            entry++;
        }
    }
}
