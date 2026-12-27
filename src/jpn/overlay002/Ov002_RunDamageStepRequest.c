#include "../game/ov002_battle.h"

extern void Ov002_QueueSetDuelFlag(int bit, int val);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern int Ov002_RunBattleStep(int a);

int Ov002_RunDamageStepRequest(int a, int b)
{
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        data_ov002_022cf08c.battleStep = 6;
        data_ov002_022cf08c.battleStepState = 1;
        Ov002_QueueSetDuelFlag(0, 1);
        Ov002_QueueSetPlayerFlag(a, 0x13, 1);
        if (b != 0) {
            Ov002_QueueCommand(
                    (unsigned short)((BATTLE.player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_SET_ATTACK_USED), (unsigned short)BATTLE.slot, 1, 0);
        }
        BATTLE.shortRoute = 1;
        data_ov002_022cf08c.requestState++;
        break;
    case 1:
        Ov002_RunBattleStep(a);
        return data_ov002_022cf08c.battleStep >= 9;
    }
    return 0;
}
