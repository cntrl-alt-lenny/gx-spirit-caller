#include "../game/ov002_effect_steps.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

extern int Card_HasSameName(int first, int second);

/* Shows the top card of the player's deck. It goes to the hand if it has the name in targets[0],
 * else to the grave. */
int Ov002_ResolveArchfiendsOath(Ov002Effect *effect) {
    if (DUEL.players[effect->player & 1].deckCount != 0) {
        Ov002_QueueFlipDeckTopDisplay(effect->player);
        Ov002_QueueShowTargetAtDeckTop(effect->player);

        if (Card_HasSameName(DUEL.players[effect->player & 1].deck[0].id, effect->targets[0]) !=
                0) {
            Ov002_AddDeckCardToHand(effect->player, &DUEL.players[effect->player & 1].deck[0]);
        } else {
            Ov002_SendDeckTopToGrave(effect->player, 1, 0);
        }
    }
    return 0;
}
