#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* At damage calculation, for the defending player, whose card must be in defence (mode not 0): the
 * attacker's ATK (low half of the value) is below the defender's compared stat (high half) and the
 * attacker is not immune. */
int Ov002_CanActivateOnDefenceExceedingAttack(Ov002Effect *effect) {
    int defendingPlayer = 1 - TURN.turnPlayer;
    unsigned int event = effect->event;
    Ov002BattleCard *defender = &gOv002_BattleSides[defendingPlayer];

    if (event == EVENT_CALCULATE_DAMAGE && defendingPlayer == effect->player) {
        if (defender->mode != 0) {
            u16 attackerAttack = *(u16 *)((char *)effect + 0x14);
            u16 defenderStat = *(u16 *)((char *)effect + 0x16);
            if (attackerAttack < defenderStat) {
                int attacker = BATTLE.player;
                int attackerSlot = BATTLE.slot;
                if (Ov002_IsSlotUnaffectedByEffect(effect, attacker, attackerSlot) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
