#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueSetSlotCounterByAddition(int player, int slot, unsigned int amount);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

void Ov002_TriggerDarkRoomOfNightmare(int player) {
    int side = 1 - player;
    int slot = FIRST_BACK_ROW;
    Ov002Player *row = &DUEL.players[side & 1];

    for (; slot < FIELD_SLOT; slot++) {
        if (Ov002_IsCardActiveAt(side, slot, DARK_ROOM_OF_NIGHTMARE)) {
            if (((row->slots[slot].flags >> 5) & 1) == 0) {
                if (Ov002_TryTriggerEffect((((side << 31) & 0x80000000) | 0x200000) |
                                                   (((unsigned)slot << 16) & 0x1f0000) |
                                                   DARK_ROOM_OF_NIGHTMARE,
                            (unsigned short)(row->slots[slot].card.player +
                                             row->slots[slot].card.index * 2),
                            0)) {
                    Ov002_QueueSetSlotFlag(side, slot, 5, 1);
                    Ov002_QueueSetSlotCounterByAddition(side, slot, 1);
                }
            } else {
                Ov002_QueueSetSlotCounterByAddition(side, slot, 1);
            }
        }
    }
}
