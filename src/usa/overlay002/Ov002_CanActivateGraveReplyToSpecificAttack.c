#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_CanRemoveFromGrave(int player, int ownerPlayer);
extern int Card_IsInCard6826Group(int card);
extern int Card_IsPhantomBeast(int card);

/* Needs a pending attack event and the other player's attack on a face-up monster.
 * For cards 0x1aac and 0x1b2c the attacked monster must also be on a fixed card list. */
int Ov002_CanActivateGraveReplyToSpecificAttack(Ov002Effect *effect) {
    unsigned i;

    if (Ov002_FindLastInGraveById(effect->player, effect->id) < 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    for (i = 0; i < EFFECTS.eventCount; i++) {
        if (EFFECTS.events[i] == EVENT_ATTACK && EFFECTS.details[i] != 0 &&
                BATTLE.player == 1 - effect->player && BATTLE.direct == 0 &&
                DUEL.players[BATTLE.other & 1].slots[BATTLE.otherSlot].faceUp != 0) {
            switch (effect->id) {
            case 0x1aac:
                if (Card_IsInCard6826Group(Ov002_GetSlotCardId(BATTLE.other, BATTLE.otherSlot)) == 0) {
                    return 0;
                }
                break;
            case 0x1b2c:
                if (Card_IsPhantomBeast(Ov002_GetSlotCardId(BATTLE.other, BATTLE.otherSlot)) == 0) {
                    return 0;
                }
                break;
            }
            return 1;
        }
    }
    return 0;
}
