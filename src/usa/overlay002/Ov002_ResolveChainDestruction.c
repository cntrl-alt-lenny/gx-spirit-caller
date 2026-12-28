#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);
extern void Ov002_DestroyDeckCard(int player, int index, int opposing);
extern void Ov002_DestroyExtraDeckCard(int player, int index, int opposing);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);

/* Destroys every card with the name in targets[2] in the hand, Deck and Fusion Deck of the player
 * on whose side the target is. */
int Ov002_ResolveChainDestruction(Ov002Effect *effect) {
    int player = (u8)Ov002_GetTargetSlot(effect, 0);
    int cardId = effect->targets[2];

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Card_IsToken(cardId)) {
            return 0;
        }
    case 0x7f: {
        int i;
        for (i = DUEL.players[player & 1].handCount - 1; (int)i >= 0; i--) {
            if (Card_HasSameName(DUEL.players[player & 1].hand[i].id, cardId)) {
                void *card = Ov002_GetCardWord(player, HAND, i);
                Ov002_DestroyHandCard(player, i, card, player != effect->player);
            }
        }
        return 0x7e;
    }
    case 0x7e: {
        Ov002CardWord *card;
        unsigned int i;
        i = DUEL.players[player & 1].deckCount - 1;
        if ((int)i >= 0) {
            card = &DUEL.players[player & 1].deck[i];
            do {
                if (Card_HasSameName(card->id, cardId)) {
                    Ov002_DestroyDeckCard(player, i, player != effect->player);
                }
                card--;
            } while ((int)--i >= 0);
        }
        for (i = DUEL.players[player & 1].extraCount - 1; (int)i >= 0; i--) {
            if (Card_HasSameName(DUEL.players[player & 1].extra[i].id, cardId)) {
                Ov002_DestroyExtraDeckCard(player, i, player != effect->player);
            }
        }
        return 0x7d;
    }
    case 0x7d:
        if (!Card_IsFusion(cardId)) {
            Ov002_QueueWait(15);
            Ov002_QueueDeckShuffle(player);
        }
        return 0x78;
    }
    return 0;
}
