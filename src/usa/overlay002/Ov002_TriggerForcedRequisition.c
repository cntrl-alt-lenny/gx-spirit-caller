#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueSetSlotCounterByAddition(int player, int slot, unsigned int amount);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

/* The player's hand lost a card. The first one triggers each active Forced Requisition of that
 * player and sets flag 5; while the flag is set, every further card adds one to the counter. */
void Ov002_TriggerForcedRequisition(int player) {
    int slot;
    int id;
    Ov002CardWord *card;
    char *cursor;
    int eventPlayer;
    char *base;

    if (Ov002_CountActiveCardsOf(player, FORCED_REQUISITION, -1) == 0) {
        return;
    }
    base = (char *)&DUEL + PLAYER_OFFSET(player);
    eventPlayer = (u8)player;
    card = &(&CURSOR_SLOT(base))[FIRST_BACK_ROW].card;
    cursor = base + SLOT_OFFSET(FIRST_BACK_ROW);
    for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
        id = card->id;
        if (id == FORCED_REQUISITION) {
            u32 flags = CURSOR_SLOT(cursor).flags;

            if (EFFECT_ACTIVE(CURSOR_SLOT(cursor).faceUp, flags)) {
                if (!((flags >> 5) & 1)) {
                    Ov002_QueueSetSlotFlag(player, slot, 5, 1);
                    Ov002_QueueSetSlotCounter(player, slot, 0);
                    Ov002_TryTriggerEffect(CARD_TRIGGER(TRIGGER_BITS(29), player, slot, id),
                            (u16)COPY_AT(card), eventPlayer);
                } else {
                    Ov002_QueueSetSlotCounterByAddition(player, slot, 1);
                }
            }
        }
        card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
        cursor += sizeof(Ov002Slot);
    }
}
