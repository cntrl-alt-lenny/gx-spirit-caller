#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

union Param {
    u32 value;
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 rest : 22;
    } b;
};
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_TriggerCardOfSafeReturn(void) {
    int changed = 0;
    int player, pass, slot;
    int id, copy;
    Ov002CardWord *card;
    char *cursor;

    union Param param;
    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        card = &SLOT(player, FIRST_BACK_ROW).card;
        cursor = ROW_BYTES(player) + SLOT_OFFSET(FIRST_BACK_ROW);
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            id = card->id;
            copy = CURSOR_SLOT(cursor).counter;
            if (id == CARD_OF_SAFE_RETURN && copy != 0) {
                u32 flags;
                Ov002_QueueSetSlotCounter(player, slot, 0);
                flags = CURSOR_SLOT(cursor).flags;
                if (EFFECT_ACTIVE(CURSOR_SLOT(cursor).faceUp, flags)) {
                    param.b.player = player;
                    param.b.copy = copy;
                    Ov002_TryTriggerEffect(
                            ((player << 31) & 0x80000000) | 0x200000 | 0x10000000 |
                                    ((u32)((unsigned long long)slot << 16) & 0x1f0000) | (u16)id,
                            (u16)(COPY_AT(card)), param.value);
                    changed = 1;
                }
            }
            card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
            cursor += sizeof(Ov002Slot);
        }
    }
    return changed;
}
