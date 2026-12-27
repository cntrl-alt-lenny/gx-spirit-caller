#include "../game/ov002_summon.h"

extern void Ov002_ShowPrompt(int player, int text);
extern int func_ov002_021de4e4(int, int, int);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterRequiredSummonMonster(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int, int, int));

int Ov002_PayVampireGenesisCost(void) {
    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterRequiredSummonMonster);
        } else {
            Ov002_ShowPrompt(SUMMON.player, 0x7e);
            func_ov002_02259204((int)Ov002_FilterRequiredSummonMonster);
        }
        data_ov002_022cd238.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0) {
            return -1;
        }
        func_ov002_021de4e4(TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex, 0);
        data_ov002_022cd238.phase++;
        return 0;
    case 2:
        return 1;
    }
    return 0;
}
