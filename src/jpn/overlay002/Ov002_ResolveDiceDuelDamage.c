#include "../game/ov002_effect_steps.h"

#define ROLL_COUNT EFFECTS.targetIndex

extern void Ov002_RequestDieRoll(int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);

/* Repeat ties. Rolls 1 to 5 deal 500 times the winning roll. A winning six deals 6000. */
int Ov002_ResolveDiceDuelDamage(Ov002Effect *effect) {
    int state = EFFECTS.resolveResult;
    u32 side = TURN.turnPlayer ^ ROLL_COUNT;

    switch (state) {
    case RESOLVE_BEGIN:
        ROLL_COUNT = 0;
        return 0x7f;
    case 0x7f: {
        int sourceSlot;
        if (side == effect->player) {
            sourceSlot = effect->slot;
        } else {
            sourceSlot = -1;
        }
        Ov002_RequestDieRoll(side, sourceSlot);
        return 0x7e;
    }
    case 0x7e: {
        int loser;
        int winningRoll;
        int rolls;
        effect->targets[side] = DUEL.replyValues[0];
        rolls = ++ROLL_COUNT;
        if (rolls < 2) {
            return 0x7f;
        }
        if (effect->targets[0] == effect->targets[1]) {
            return RESOLVE_BEGIN;
        }
        loser = (effect->targets[0] > effect->targets[1]);
        winningRoll = effect->targets[1 - loser];
        Ov002_DealEffectDamage(effect, loser, winningRoll == 6 ? 6000 : winningRoll * 500);
        return 0;
    }
    }
    return 0;
}
