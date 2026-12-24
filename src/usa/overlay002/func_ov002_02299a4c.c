#include "../game/ov002_duel.h"

extern int data_ov002_022cd444[];

extern int Ov002_CanStillEnterBattlePhase(int x);
extern int func_ov002_02259ff8(int x);
extern int func_ov002_02285cc0(void *self, void *arg1);
extern int func_ov002_02297b70(void *thing, int flag);
extern void func_ov002_02244efc(int a, unsigned int b);
extern int Ov002_RunBattleStep(int a);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_02299a4c(void)
{
    int a = data_ov002_022cf08c.turnPlayer;
    switch (data_ov002_022cd444[2]) {
    case 0:
        if (!Ov002_CanStillEnterBattlePhase(a)) return 1;
        if (func_ov002_02259ff8(a)) {
            if (!func_ov002_02285cc0((void *)a, 0)) return 1;
        }
        if (func_ov002_02297b70((void *)a, 1)) return 0;
        data_ov002_022cf08c.battleStep = 0;
        data_ov002_022cf08c.battleStepState = 0;
        data_ov002_022cd444[2]++;
        break;
    case 1:
        func_ov002_02244efc(3, 0);
        data_ov002_022cd444[2]++;
        break;
    case 2:
        if (Ov002_RunBattleStep(a)) {
            if (data_ov002_022cf08c.endAfterBattle) return 1;
            data_ov002_022cd444[2]++;
        }
        break;
    case 3:
        Ov002_QueueCommand((a ? 0x8000 : 0) | 0x10, 0, 0, 0);
        return 1;
    }
    return 0;
}
