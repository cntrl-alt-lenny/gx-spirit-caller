#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern void Ov002_QueueSetHandOpen(int player, int open);

/* Opens both hands and discards all their monsters, the turn player's first. Then each hand closes,
 * unless another card keeps it open. */
int Ov002_ResolveRoyalTribute(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_QueueSetHandOpen(effect->player, 1);
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        EFFECTS.targetIndex = 0;        /* counts the hands done */
        return 0x7f;
    case 0x7f: {
        u32 i;
        int player = DUEL.turnPlayer ^ EFFECTS.targetIndex;

        for (i = 0; i < DUEL.players[player & 1].handCount; i++) {
            if (Card_IsMonster(DUEL.players[player & 1].hand[i].id))
                Ov002_DiscardHandCard(player, i, player != effect->player ? 1 : 0);
        }
        ++EFFECTS.targetIndex;
        return EFFECTS.targetIndex < 2 ? 0x7f : 0x7e;
    }
    case 0x7e:
        Ov002_QueueSetHandOpen(effect->player, 0);
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
