#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_CanActivateOnDefenceExceedingAttack(Ov002Effect *effect) {
    int defendingPlayer = 1 - TURN.turnPlayer;
    unsigned int event = effect->event;
    Ov002BattleCard *defender = &gOv002_BattleSides[defendingPlayer];

    if (event == 13 && defendingPlayer == effect->player) {
        if (defender->mode != 0) {
            unsigned short attack = *(unsigned short *)((char *)effect + 0x14);
            unsigned short defence = *(unsigned short *)((char *)effect + 0x16);
            if (attack < defence) {
                int attacker = BATTLE.player;
                int attackerSlot = BATTLE.slot;
                if (func_ov002_021c1d64(effect, attacker, attackerSlot) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
