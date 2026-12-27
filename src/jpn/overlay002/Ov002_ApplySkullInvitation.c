#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);

int Ov002_ApplySkullInvitation(void) {
    int changed = 0;
    int pass, player, slot, affectedPlayer;
    Ov002CardWord *card;
    char *cursor;

    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        card = &SLOT(player, FIRST_BACK_ROW).card;
        cursor = ROW_BYTES(player) + SLOT_OFFSET(FIRST_BACK_ROW);
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            if (card->id == SKULL_INVITATION && CURSOR_SLOT(cursor).counter != 0) {
                u32 flags;
                Ov002_QueueSetSlotCounter(player, slot, 0);
                flags = CURSOR_SLOT(cursor).flags;
                if (EFFECT_ACTIVE(CURSOR_SLOT(cursor).faceUp, flags)) {
                    affectedPlayer = TURN.turnPlayer;
                    Ov002_QueueCardActivation(player, slot, COPY_AT(card));
                    Ov002_QueueLoseLifePointsByEffect(affectedPlayer,
                            ((CURSOR_SLOT(cursor).counter >> (affectedPlayer * 8)) & 0xff) * 300,
                            affectedPlayer != player, SKULL_INVITATION);
                    affectedPlayer ^= 1;
                    Ov002_QueueLoseLifePointsByEffect(affectedPlayer,
                            ((CURSOR_SLOT(cursor).counter >> (affectedPlayer * 8)) & 0xff) * 300,
                            affectedPlayer != player, SKULL_INVITATION);
                    changed = 1;
                }
            }
            card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
            cursor += sizeof(Ov002Slot);
        }
    }
    return changed;
}
