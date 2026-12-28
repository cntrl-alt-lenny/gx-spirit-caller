#include "../game/ov002_field.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsFieldSpell(int cardId);

/* Does the player have a monster that keeps the opponent from attacking directly? An active card
 * 0x164e does not, nor an active The Legendary Fisherman while Umi is in force. */
int Ov002_HasDirectAttackBlocker(int player) {
    int slot;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        int cardId = Ov002_GetSlotCardId(player, slot);

        if (cardId != 0) {
            u32 flags = SLOT(player, slot).flags;
            u32 faceUp = SLOT(player, slot).faceUp;

            if (EFFECT_ACTIVE(faceUp, flags)) {
                switch (cardId) {
                case THE_LEGENDARY_FISHERMAN:
                    if (Ov002_IsFieldSpell(UMI) != 0) {
                        continue;
                    }
                    break;
                case 0x164e:
                    continue;
                }
            }
            return 1;
        }
    }
    return 0;
}
