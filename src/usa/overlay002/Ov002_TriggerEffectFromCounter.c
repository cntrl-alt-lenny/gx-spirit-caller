#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);

int Ov002_TriggerEffectFromCounter(int cardId) {
    int side, slot, pass, firstSlot, lastSlot;

    if (Card_IsMonster(cardId) != 0) {
        firstSlot = 0;
        lastSlot = LAST_MONSTER_SLOT;
    } else {
        firstSlot = FIRST_BACK_ROW;
        lastSlot = FIELD_SLOT - 1;
    }
    for (pass = 0; pass < 2; pass++) {
        side = DUEL.turnPlayer ^ pass;
        for (slot = firstSlot; slot <= lastSlot; slot++) {
            if (cardId == Ov002_GetSlotCardId(side, slot) && SLOT(side, slot).faceUp &&
                    !(((SLOT(side, slot).flags >> 1) | (SLOT(side, slot).flags >> 2)) & 1) &&
                    SLOT(side, slot).counter) {
                Ov002_TryTriggerEffect(((side << 31) & 0x80000000) | 0x200000 |
                                               ((slot << 16) & 0x1f0000) | (unsigned short)cardId,
                        (unsigned short)(SLOT(side, slot).card.index * 2 +
                                         SLOT(side, slot).card.player),
                        SLOT(side, slot).counter);
                Ov002_QueueSetSlotCounter(side, slot, 0);
                return 1;
            }
        }
    }
    return 0;
}
