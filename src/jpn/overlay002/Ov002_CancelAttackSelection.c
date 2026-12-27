#include "../game/ov002_battle.h"

extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);

/* A cancelled replay still uses up the attack. */
void Ov002_CancelAttackSelection(int player, int slot) {
    DUEL.battleStep = CHOOSE_ATTACKER;
    DUEL.battleStepState = 0;
    if (BATTLE.replay == 0) {
        return;
    }
    {
        int playerBit = player ? DUEL_CMD_PLAYER_BIT : 0;
        u16 command = (u16)(playerBit | DUEL_CMD_SET_ATTACK_USED);
        u16 attackerSlot = (u16)slot;

        Ov002_QueueCommand(command, attackerSlot, 1, 1);
    }
}
