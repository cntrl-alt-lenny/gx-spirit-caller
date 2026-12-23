#include "game/ov002_duel.h"

struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };

extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_021af9d0(int player, int phase, int card, int arg);
extern int *func_ov002_021afb74(void);
extern int func_ov002_021bc618(int arg0);
extern int func_ov002_021be384(int a0, int a1, int a2);
extern int func_ov002_021bf294(int a, int b, int c, int d, int e);
extern int func_ov002_021ca2b8(int a);
extern void func_ov002_021d479c(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern int func_ov002_022536e8(void *self, int arg1, int arg2);
extern int func_ov002_02259f98(int player);
extern int func_ov002_022627ac(int a);
extern int func_ov002_022662e4(int arg0);
extern int func_ov002_02266358(int self);
extern void func_ov002_0227ac64(int a, struct Record *b, int c, int d, u32 e);

int func_ov002_022663cc(void) {
    void *self = *(void * *)&data_ov002_022cf16c.turnPlayer;
    int player = (int)self;
    int a, b, other;
    switch (data_ov002_022cf16c.lastTurnState) {
    case 0:
        data_ov002_022cf16c.savedPhase = data_ov002_022cf16c.phase;
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 1:
        if (func_ov002_021bc618(player) && func_ov002_021ca2b8(player) && func_ov002_022536e8(self, 0x151e, 0)) {
            func_ov002_021ae400(player, 0x11d);
            data_ov002_022cf16c.lastTurnState++;
        } else {
            data_ov002_022cf16c.lastTurnState = 8;
        }
        return 0;
    case 2:
        func_ov002_021af9d0(player, 6, 0x151e, 0);
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 3:
        func_ov002_0227ac64(player, (struct Record *)func_ov002_021afb74(), 1, 0, 0x151e0000);
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 4:
        if (func_ov002_02259f98(player)) {
            a = func_ov002_022662e4(player);
            other = 1 - player;
            b = func_ov002_02266358(other);
            if (a >= 0 && b >= 0 && func_ov002_021be384(player, a, 1) && func_ov002_021bf294(player, a, other, b, 1)) {
                data_ov002_022cf16c.lastTurnState++;
                return 0;
            }
        }
        return 1;
    case 5:
        if (data_ov002_022cf16c.savedPhase == 3) {
            data_ov002_022cf16c.battleStep = 1;
            data_ov002_022cf16c.battleStepState = 0;
        } else {
            data_ov002_022cf16c.battleStep = 0;
            data_ov002_022cf16c.battleStepState = 0;
        }
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 6:
        if (func_ov002_022627ac(player)) data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 7:
        if (data_ov002_022cf16c.savedPhase != 3) {
            func_ov002_021d479c((data_ov002_022cf16c.savedPhase + 12) | (player ? 0x8000 : 0), 0, 0, 0);
        }
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    default:
        return 1;
    }
}
