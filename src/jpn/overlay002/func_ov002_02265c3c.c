#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_02299b8c(void);
extern void func_ov002_022591d0(int arg);
extern int Ov002_CanStillEnterBattlePhase(int x);
extern int func_ov002_02259ff8(int x);
extern int func_ov002_021ae4f4(int x);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_02259fb0(int player);
extern void func_ov002_02244efc(int a, u32 b);
extern int Ov002_RunBattleStep(int a);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02265c3c(void) {
    int i;
    int player = data_ov002_022cf08c.turnPlayer;
    int flag = (data_ov002_022cf08c.players[player & 1].slots[11].flags >> 24) & 1;
    int check = Ov002_SlotHasEffect(player, 11, 0x13b1);
    switch (data_ov002_022cf08c.stepState) {
    case 0:
        data_ov002_022cf08c.endAfterBattle = 0;
        if (flag != 0) return 1;
        if (check) { data_ov002_022cf08c.stepState = 10; return 0; }
        Ov002_QueueCommand((player ? 0x8000 : 0) | 14, 0, 0, 0);
        data_ov002_022cf08c.selectionDone = 0;
        data_ov002_022cf08c.stepState++;
        return 0;
    case 1:
        data_ov002_022cf08c.stepState++;
    case 2:
        if (data_ov002_022cd664[player] == 1) {
            if (func_ov002_02299b8c()) data_ov002_022cf08c.stepState = 30;
            return 0;
        }
        func_ov002_022591d0(2);
        data_ov002_022cf08c.stepState++;
        return 0;
    case 3:
        if (data_ov002_022cf08c.selectionDone) {
            data_ov002_022cf08c.actionRunning = 1;
            data_ov002_022cf08c.stepState--;
            return 0;
        }
        switch (data_ov002_022cf08c.selectedAction - 13) {
        case 3:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                data_ov002_022cf08c.endAfterBattle = 0;
                data_ov002_022cf08c.battleStep = 0;
                data_ov002_022cf08c.stepState = 21;
                return 0;
            }
            break;
        case 5:
            if (func_ov002_02259ff8(player)) {
                data_ov002_022cf08c.stepState = 30;
                return 0;
            }
            break;
        }
        {
            int a = func_ov002_02259ff8(player) ? 32 : 0;
            int b = Ov002_CanStillEnterBattlePhase(player) ? 8 : 0;
            b |= 1 << data_ov002_022cf08c.phase;
            b |= a;
            func_ov002_021ae4f4(b);
        }
        data_ov002_022cf08c.stepState = 20;
        return 0;
    case 10:
        if (data_ov002_022cd664[player] == 1) {
            if (Ov002_CanStillEnterBattlePhase(player)) data_ov002_022cf08c.dialogResult = 3;
            else data_ov002_022cf08c.dialogResult = 5;
            data_ov002_022cf08c.stepState = 20;
        } else {
            func_ov002_021ae320(player, 0x135);
            data_ov002_022cf08c.stepState++;
        }
        return 0;
    case 11:
        {
            int a;
            if (!func_ov002_02259fb0(player) && Ov002_CanStillEnterBattlePhase(player)) a = 8;
            else a = 0;
            { int b = func_ov002_02259ff8(player) ? 32 : 0;
              b |= a;
              func_ov002_021ae4f4(b); }
        }
        data_ov002_022cf08c.stepState = 20;
        return 0;
    case 20:
        switch (data_ov002_022cf08c.dialogResult) {
        case 3:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                data_ov002_022cf08c.endAfterBattle = 0;
                data_ov002_022cf08c.battleStep = 0;
                data_ov002_022cf08c.stepState++;
                return 0;
            }
            break;
        case 5:
            data_ov002_022cf08c.stepState = 30;
            return 0;
        }
        data_ov002_022cf08c.stepState = 2;
        return 0;
    case 21:
        if (data_ov002_022cf08c.phase == 2 || data_ov002_022cf08c.phase == 4) func_ov002_02244efc(3, 0);
        data_ov002_022cf08c.stepState++;
        return 0;
    case 22:
        if (Ov002_RunBattleStep(player)) {
            if (data_ov002_022cf08c.endAfterBattle) return 1;
            Ov002_QueueCommand((player ? 0x8000 : 0) | 16, 0, 0, 0);
            data_ov002_022cf08c.stepState = 2;
        }
        return 0;
    case 30:
        if (data_ov002_022cf08c.phase == 2 || data_ov002_022cf08c.phase == 4) {
            Ov002Player *bank = &data_ov002_022cf08c.players[player & 1];

            for (i = 0; i <= 4; i++) {
                int id = Ov002_GetSlotCardId(player, i);
                if (id == 0x1954 && bank->slots[i].active) {
                    Ov002CardWord *f = &bank->slots[i].card;
                    u32 packed = ((u32)(player << 31) & 0x80000000) | 0x600000 | (((u32)i << 16) & 0x1f0000) | (u16)id;
                    if (func_ov002_021e2fc4(packed, (u16)(f->index * 2 + f->player), 0)) return 0;
                }
            }
            func_ov002_02244efc(4, 0);
        }
        return 1;
    }
    return 0;
}
