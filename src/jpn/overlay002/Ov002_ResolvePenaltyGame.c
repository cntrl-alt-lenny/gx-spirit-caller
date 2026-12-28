#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* targets[2] picks which of two marks the opponent gets. */
int Ov002_ResolvePenaltyGame(Ov002Effect *effect) {
    switch (effect->targets[2]) {
    case 1: {
        u32 player = effect->player;
        u32 turnPlayer = TURN.turnPlayer;
        u8 turns = (player != turnPlayer) + 1;
        Ov002_AddPlayerEffect(1 - player, effect->id, (u16)((turns << 4) | 1), 0);
        break;
    }
    case 2:
        Ov002_AddPlayerEffect(1 - effect->player, effect->id, 1, 1);
        break;
    }
    return 0;
}
