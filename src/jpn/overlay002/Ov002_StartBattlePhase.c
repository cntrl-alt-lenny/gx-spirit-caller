#include "../game/ov002_duel.h"

extern int func_ov002_02259fb0(int player);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021b40c4(int arg0, int arg1, int arg2);
extern void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int unused2, int unused3);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);

int Ov002_StartBattlePhase(int player) {
    int result;
    switch (data_ov002_022cf08c.battleStepState) {
    case 0:
        if (func_ov002_02259fb0(player)) {
            Ov002_QueueRemoveSlotEffect(player, 0xb, 0x16a1, 1);
            func_ov002_021ae320(player, 0x136);
            data_ov002_022cf08c.battleStep = 13;
            data_ov002_022cf08c.battleStepState = 0;
            data_ov002_022cf08c.endAfterBattle = 1;
            return 0;
        }
        Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x18), 1, 0, 0);
        Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0xf), 0, 0, 0);
        data_ov002_022cf08c.battleStepState++;
    case 1:
        result = func_ov002_021b40c4(player, 0xb, 0x1a7a);
        if (result >= 0) {
            Ov002_QueueUpdateEffectNodeToClear(player, 0xb, 0x1a7a, result);
            func_ov002_021e2fc4((((unsigned)player << 31) & 0x80000000) | 0x0a501a7a, 0, result);
            return 0;
        }
        break;
    }
    return 1;
}
