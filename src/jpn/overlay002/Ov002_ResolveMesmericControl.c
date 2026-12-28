#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Put the effect on the player chosen by Ov002_ChooseOpponent. It ends with that player's turn:
 * this turn if it is theirs, else the next one. */
int Ov002_ResolveMesmericControl(Ov002Effect *effect) {
    int player = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    Ov002_AddPlayerEffect(player, effect->id, (u16)(((u8)(TURN.turnPlayer != player) << 4) | 1), 0);
    return 0;
}
