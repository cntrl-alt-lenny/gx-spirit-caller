#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveApplyOpposingPlayerEffectByTurn(Ov002Effect *effect) {
    int player = effect->player;
    int flag = (TURN.turnPlayer == 1 - player) ? 1 : 0;
    unsigned short packed = (unsigned short)(((unsigned char)(flag + 1) << 4) | 1);

    Ov002_AddPlayerEffect(1 - player, effect->id, packed, 0);
    return 0;
}
