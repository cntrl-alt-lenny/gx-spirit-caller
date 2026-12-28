#include "../game/ov002_summon.h"

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_RemoveOwnSlotFromPlay(int a, int b, int c);
extern void func_ov002_02259204(Ov002AiFilter filter);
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
            func_ov002_02259204(Ov002_FilterRequiredSummonMonster);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0) {
            return -1;
        }
        Ov002_RemoveOwnSlotFromPlay(TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex, 0);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2:
        return 1;
    }
    return 0;
}
