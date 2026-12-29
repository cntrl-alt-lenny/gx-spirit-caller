#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_selection.h"

/* Selection filter: allow the hand cards of these five that the running effect has not summoned yet.
 * Ov002_ResolveSummonDistinctDarkScorpions keeps one bit for each card in targets[0]. */
int Ov002_GetUnusedDarkScorpionAction(int player, int area, int index) {
    Ov002Effect *effect = EFFECTS.effect;

    if (player == effect->player && area == HAND) {
        int id = DUEL.players[player & 1].hand[index].id;

        switch (id) {
        case DARK_SCORPION_BURGLARS:
            if (!(effect->targets[0] & 1)) {
                return PICK_TARGET_MASK;
            }
            break;
        case CLIFF_THE_TRAP_REMOVER:
            if (!(effect->targets[0] & 2)) {
                return PICK_TARGET_MASK;
            }
            break;
        case DARK_SCORPION_CHICK_THE_YELLOW:
            if (!(effect->targets[0] & 4)) {
                return PICK_TARGET_MASK;
            }
            break;
        case DARK_SCORPION_GORG_THE_STRONG:
            if (!(effect->targets[0] & 8)) {
                return PICK_TARGET_MASK;
            }
            break;
        case DARK_SCORPION_MEANAE_THE_THORN:
            if (!(effect->targets[0] & 0x10)) {
                return PICK_TARGET_MASK;
            }
            break;
        }
    }
    return 0;
}
