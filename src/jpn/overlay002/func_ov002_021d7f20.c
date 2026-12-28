#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetGravePositionByWord(int player, Ov002CardWord *card);
extern int Card_IsFusion(int id);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowHandCard(int player, int copy);

/* Moves a card of this player's grave to the other player's hand, or Fusion Deck for a Fusion
 * monster. Returns 0 if the card is not in the grave. */
int Ov002_QueueGraveToOtherHandOrExtra(Ov002Effect *self, u32 player, Ov002CardWord *card) {
    u32 value;
    u32 other;
    u16 otherBit;
    u32 opposingEffect;
    u32 area;
    u16 from;
    u16 to;
    u32 copy;
    if (Ov002_GetGravePositionByWord(player, card) != 0) {
        other = 1 - player;
        opposingEffect = self->player == other ? 0 : 1;
        otherBit = other & 1;
        value = DUEL.players[otherBit].handCount;
        area = Card_IsFusion(card->id) ? EXTRA_DECK : HAND;
        copy = card->player + (card->index << 1);
        from = (u16)(((copy << 22) >> 16) | ((player & 1) | (GRAVE << 1)));
        to = (u16)((otherBit | ((area << 27) >> 26)) | ((value << 22) >> 16));
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, from, to, opposingEffect);
        if (Card_IsFusion(card->id) == 0) {
            Ov002_QueueShowHandCard(other, card->player + (card->index << 1));
        }
        return 1;
    }
    return 0;
}
