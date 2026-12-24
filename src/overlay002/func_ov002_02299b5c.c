#include "game/ov002_duel.h"

extern int data_ov002_022cd524[];

extern int Ov002_CanStillEnterBattlePhase(int x);
extern int func_ov002_0225a0e0(int x);
extern int func_ov002_02285dd0(void *self, void *arg1);
extern int func_ov002_02297c80(void *thing, int flag);
extern void func_ov002_02244fe4(int a, unsigned int b);
extern int Ov002_RunBattleStep(int a);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_02299b5c(void)
{
    int a = data_ov002_022cf16c.turnPlayer;
    switch (data_ov002_022cd524[2]) {
    case 0:
        if (!Ov002_CanStillEnterBattlePhase(a)) return 1;
        if (func_ov002_0225a0e0(a)) {
            if (!func_ov002_02285dd0((void *)a, 0)) return 1;
        }
        if (func_ov002_02297c80((void *)a, 1)) return 0;
        data_ov002_022cf16c.battleStep = 0;
        data_ov002_022cf16c.battleStepState = 0;
        data_ov002_022cd524[2]++;
        break;
    case 1:
        func_ov002_02244fe4(3, 0);
        data_ov002_022cd524[2]++;
        break;
    case 2:
        if (Ov002_RunBattleStep(a)) {
            if (data_ov002_022cf16c.endAfterBattle) return 1;
            data_ov002_022cd524[2]++;
        }
        break;
    case 3:
        Ov002_QueueCommand((a ? 0x8000 : 0) | 0x10, 0, 0, 0);
        return 1;
    }
    return 0;
}
