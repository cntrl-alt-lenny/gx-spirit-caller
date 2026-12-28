#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_CanActivateOnDefenceExceedingAttack(Ov002Effect *effect) {
    int defendingPlayer = 1 - TURN.turnPlayer;
    u32 event = effect->event;
    Ov002BattleCard *defender = &gOv002_BattleSides[defendingPlayer];

    if (event == EVENT_CALCULATE_DAMAGE && defendingPlayer == effect->player) {
        if (defender->mode != 0) {
            u16 *stats = (u16 *)&effect->value;
            u16 attackerAttack = stats[0];
            u16 defenderStat = stats[1];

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
