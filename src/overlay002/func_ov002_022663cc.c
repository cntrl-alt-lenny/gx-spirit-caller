#include "game/ov002_duel.h"

struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };

extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021be384(int a0, int a1, int a2);
extern int Ov002_CanAttackMonster(int a, int b, int c, int d, int e);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern int Ov002_CountListableCards(void *self, int arg1, int arg2);
extern int func_ov002_02259f98(int player);
extern int Ov002_RunBattleStep(int a);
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
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CanSpecialSummon(player) && Ov002_CountListableCards(self, 0x151e, 0)) {
            func_ov002_021ae400(player, 0x11d);
            data_ov002_022cf16c.lastTurnState++;
        } else {
            data_ov002_022cf16c.lastTurnState = 8;
        }
        return 0;
    case 2:
        Ov002_OpenCardList(player, 6, 0x151e, 0);
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 3:
        func_ov002_0227ac64(player, (struct Record *)Ov002_GetChosenListCard(), 1, 0, 0x151e0000);
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 4:
        if (func_ov002_02259f98(player)) {
            a = func_ov002_022662e4(player);
            other = 1 - player;
            b = func_ov002_02266358(other);
            if (a >= 0 && b >= 0 && func_ov002_021be384(player, a, 1) && Ov002_CanAttackMonster(player, a, other, b, 1)) {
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
        if (Ov002_RunBattleStep(player)) data_ov002_022cf16c.lastTurnState++;
        return 0;
    case 7:
        if (data_ov002_022cf16c.savedPhase != 3) {
            Ov002_QueueCommand((data_ov002_022cf16c.savedPhase + 12) | (player ? 0x8000 : 0), 0, 0, 0);
        }
        data_ov002_022cf16c.lastTurnState++;
        return 0;
    default:
        return 1;
    }
}
