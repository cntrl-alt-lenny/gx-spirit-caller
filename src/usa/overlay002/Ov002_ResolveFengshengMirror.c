#include "../game/ov002_effect_steps.h"

extern int Card_IsSpirit(int id);
extern void Ov002_DiscardHandCard(int player, int index, int flag);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);

/* Discards a chosen Spirit from the opponent's hand, which is open during the choice. A hand of
 * other cards is only shown. */
int Ov002_ResolveFengshengMirror(Ov002Effect *effect) {
    unsigned int i;
    unsigned int count;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        count = DUEL.players[(1 - effect->player) & 1].handCount;
        if (count == 0) {
            return 0;
        }
        for (i = 0; i < count; i++) {
            if (Card_IsSpirit(DUEL.players[(1 - effect->player) & 1].hand[i].id) != 0) {
                Ov002_RequestChooseOtherHandCard(effect->player, effect->id, 1);
                return 0x7f;
            }
            count = DUEL.players[(1 - effect->player) & 1].handCount;
        }
        return 0x64;
    case 0x7f:
        Ov002_DiscardHandCard(1 - effect->player, DUEL.replyValues[0], 1);
        return 0;
    case 0x64:
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        return 0x63;
    case 0x63:
        Ov002_ShowPrompt(effect->player, MSG_NO_HAND_TARGET);
        return 0x62;
    case 0x62:
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
