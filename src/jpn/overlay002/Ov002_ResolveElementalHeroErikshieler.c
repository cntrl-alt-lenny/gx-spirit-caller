#include "../game/ov002_effect_steps.h"

extern int Ov002_QueueMoveCopyRemovedToDeck(u32 player, u32 copy);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* Both players return their removed cards to their Decks (Fusion Monsters to the Fusion Deck),
 * the turn player first. */
int Ov002_ResolveElementalHeroErikshieler(void) {
    int player = DUEL.turnPlayer ^ EFFECTS.targetIndex;
    Ov002CardWord *card;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (DUEL.players[player & 1].removedCount == 0) {
            return 0x7d;
        }
    case 0x7e:
        if (DUEL.players[player & 1].removedCount != 0) {
            card = &DUEL.players[player & 1].removed[DUEL.players[player & 1].removedCount - 1];
            Ov002_QueueMoveCopyRemovedToDeck(player, card->index * 2 + card->player);
            return 0x7e;
        }
        Ov002_QueueDeckShuffle(player);
        return 0x7d;
    case 0x7d:
        if (++EFFECTS.targetIndex < 2) {
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
