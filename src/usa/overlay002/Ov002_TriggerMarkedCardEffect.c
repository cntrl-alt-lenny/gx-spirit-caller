#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_TriggerMarkedCardEffect(int cardId) {
    int side, slot, pass, firstSlot, lastSlot;
    char *cursor;

    if (Card_IsMonster(cardId) != 0) {
        firstSlot = 0;
        lastSlot = LAST_MONSTER_SLOT;
    } else {
        firstSlot = FIRST_BACK_ROW;
        lastSlot = FIELD_SLOT - 1;
    }
    for (pass = 0; pass < 2; pass++) {
        side = TURN.turnPlayer ^ pass;

        slot = firstSlot;
        if (slot <= lastSlot) {
            cursor = (char *)(ROW_BYTES(side) + firstSlot * 20);
            do {

                if (Ov002_GetSlotCardId(side, slot) == cardId && CURSOR_SLOT(cursor).faceUp != 0 &&
                        (((CURSOR_SLOT(cursor).flags >> 1) | (CURSOR_SLOT(cursor).flags >> 2)) &
                                1) == 0 &&
                        ((CURSOR_SLOT(cursor).flags >> 5) & 1) != 0) {
                    Ov002_TryTriggerEffect(((side << 31) & 0x80000000) | 0x200000 |
                                                   ((slot << 16) & 0x1f0000) | (u16)cardId,
                            (u16)COPY(SLOT(side, slot).card), 0);
                    Ov002_QueueSetSlotFlag(side, slot, 5, 0);
                    return 1;
                }
                slot++;
                cursor = cursor + sizeof(Ov002Slot);
            } while (slot <= lastSlot);
        }
    }
    return 0;
}
