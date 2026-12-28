#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"
#include "game/ov002_command_ids.h"

extern int Ov002_FindInRemoved(u32 player, u32 copy);
extern int Card_IsFusion(int id);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowHandCard(int player, int copy);

/* Returns a removed card to the hand, or a Fusion monster to the Extra Deck. 0 if it is not among
 * the removed cards. */
int Ov002_QueueMoveCopyRemovedToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card) {
    u32 handCount;
    u16 side;
    u32 opposingEffect;
    u32 area;
    u16 from;
    u16 to;
    u32 copy;
    if (Ov002_FindInRemoved(player, card->player + (card->index << 1)) >= 0) {
        opposingEffect = effect->player == player ? 0 : 1;
        side = player & 1;
        handCount = DUEL.players[side].handCount;
        area = Card_IsFusion(card->id) ? EXTRA_DECK : HAND;
        copy = card->player + (card->index << 1);
        /* The two halfwords are Ov002MoveLocation: player, area, index. */
        from = (u16)(((copy << 22) >> 16) | (side | (REMOVED << 1)));
        to = (u16)((side | ((area << 27) >> 26)) | ((handCount << 22) >> 16));
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, from, to, opposingEffect);
        if (Card_IsFusion(card->id) == 0)
            Ov002_QueueShowHandCard(effect->player, card->player + (card->index << 1));
        return 1;
    }
    return 0;
}
