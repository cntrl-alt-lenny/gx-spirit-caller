#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueSetSlotCounterByAddition(int player, int slot, unsigned int amount);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

void Ov002_TriggerForcedRequisition(int side) {
    int slot;
    int id;
    Ov002CardWord *card;
    char *cursor;
    int eventPlayer;
    char *base;

    if (Ov002_CountActiveCardsOf(side, FORCED_REQUISITION, -1) == 0) {
        return;
    }
    base = (char *)&DUEL + PLAYER_OFFSET(side);
    eventPlayer = (unsigned char)side;
    card = (Ov002CardWord *)(base + 0x94);
    cursor = base + SLOT_OFFSET(FIRST_BACK_ROW);
    for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
        id = card->id;
        if (id == FORCED_REQUISITION) {
            u32 flags = CURSOR_SLOT(cursor).flags;
            if (EFFECT_ACTIVE(CURSOR_SLOT(cursor).faceUp, flags)) {
                if (!((flags >> 5) & 1)) {
                    Ov002_QueueSetSlotFlag(side, slot, 5, 1);
                    Ov002_QueueSetSlotCounter(side, slot, 0);
                    Ov002_TryTriggerEffect(((u32)side << 31 & 0x80000000) | 0x3a200000 |
                                                   (((u32)slot << 16) & 0x1f0000) | (u16)id,
                            (u16)(COPY_AT(card)), eventPlayer);
                } else {
                    Ov002_QueueSetSlotCounterByAddition(side, slot, 1);
                }
            }
        }
        card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
        cursor += sizeof(Ov002Slot);
    }
}
