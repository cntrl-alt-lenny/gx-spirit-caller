#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonstersInHand(int player);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);

/* Returns a card of the other player's hand to the deck. A hand without monsters is only shown. */
int Ov002_ResolveTrapDustshoot(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[(1 - effect->player) & 1].handCount == 0) {
            return 0;
        }
        if (Ov002_CountMonstersInHand(1 - effect->player) == 0) {
            return 0x64;
        }
        Ov002_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f: {
        int index = DUEL.replyValues[0];
        Ov002CardWord *card = Ov002_GetCardWord(1 - effect->player, HAND, index);
        u32 owner = card->player;

        Ov002_QueueMoveCopyHandToDeck(1 - effect->player, index, 1);
        Ov002_QueueDeckShuffle(owner);
        return 0;
    }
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
