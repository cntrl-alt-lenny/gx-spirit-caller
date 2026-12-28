#include "../game/ov002_effect_steps.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern int Card_IsFusion(int id);
extern void Ov002_QueueDeckShuffle(int player);

/* Tries to return the targets from the Graveyards to the decks, last first. Then shuffles the deck
 * of each player for whom a card other than a Fusion was tried, even if it did not move.
 * EFFECTS.targetIndex holds one bit per such player. */
int Ov002_ResolveShuffleGraveTargetsIntoDeck(Ov002Effect *effect) {
    int copy, location, player, index;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
    case 0x7f:
        if (effect->choiceCount != 0) {
            copy = Ov002_GetTargetCopy(effect, effect->choiceCount - 1);
            location = Ov002_FindCard(copy);
            player = (unsigned char)location;
            index = (u16)((u32)location >> 16);
            if (index >= 0) {
                Ov002_QueueMoveCopyGraveToDeck(player, copy, 1);
                if (Card_IsFusion(DUEL.records[copy].id) == 0) {
                    EFFECTS.targetIndex |= 1 << player;
                }
            }
            effect->choiceCount--;
            return 0x7f;
        }
        if (EFFECTS.targetIndex & (1 << effect->player)) {
            Ov002_QueueDeckShuffle(effect->player);
        }
        if (EFFECTS.targetIndex & (1 << (1 - effect->player))) {
            Ov002_QueueDeckShuffle(1 - effect->player);
        }
        return 0;
    default:
        return 0;
    }
}
