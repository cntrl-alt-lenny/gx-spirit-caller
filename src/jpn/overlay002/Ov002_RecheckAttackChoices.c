#include "../game/ov002_duel.h"
#include <runtime/string.h>

extern void Ov002_SaveAttackChoices(void *);
extern int func_ov002_021be2a4(int, int, int);
extern int func_ov002_021be1f8(int, int, int);
extern int func_ov002_021c023c(int, int);
extern int func_ov002_021c026c(int, int, int);
extern int Ov002_CanAttackMonster(int, int, int, int, int);
extern int Ov002_SlotHasEffect(int, int, int);
extern void Ov002_QueueCommand(unsigned short, unsigned short, unsigned short, unsigned short);
extern int func_ov002_0229acd0(int, int, int, int);
extern void Ov002_QueueSetSlotFlag(int, int, int, int);
typedef struct { int f0, f4, f8; int padc[3]; int f18, f1c, f20; char pad24[0xc8]; int fec, ff0; } State;
extern State gOv002_Battle;

extern unsigned char gOv002_AttackSnapshot[];
#define D(o) (*(int *)((unsigned char *)&gOv002_Battle + (o)))
#define S(o) (*(int *)((unsigned char *)&data_ov002_022d008c + (o)))
int Ov002_RecheckAttackChoices(void) {
    int buf[17];
    int failed = 0;
    Ov002_SaveAttackChoices(buf);
    if (gOv002_Battle.fec != buf[0] || gOv002_Battle.ff0 != buf[1]) {
        gOv002_Battle.f8 = 0;
        data_ov002_022cf08c.battleStepState = 0;
        data_ov002_022cf08c.battleStep = 1;
        return 1;
    }
    if (func_ov002_021be2a4(gOv002_Battle.f0, gOv002_Battle.f1c, 0) == 0) failed = 1;
    if (memcmp(gOv002_AttackSnapshot, (unsigned char *)buf, 0x44) != 0) failed = 1;
    if (gOv002_Battle.f8 != 0) {
        if (func_ov002_021c023c(gOv002_Battle.f0, gOv002_Battle.f1c) == 0) {
            if (func_ov002_021c026c(gOv002_Battle.f0, gOv002_Battle.f1c, 1) == 0) failed = 1;
        }
    } else {
        if (Ov002_CanAttackMonster(gOv002_Battle.f0, gOv002_Battle.f1c, gOv002_Battle.f4, gOv002_Battle.f20, 0) == 0) failed = 1;
    }
    if (Ov002_SlotHasEffect(gOv002_Battle.f4, 0xb, 0x177a) != 0) failed = 1;
    if (failed != 0) {
        if (func_ov002_021be1f8(gOv002_Battle.f0, gOv002_Battle.f1c, 0) == 0) {
            Ov002_QueueCommand((unsigned short)((gOv002_Battle.f0 != 0 ? 0x8000 : 0) | 0x1b), (unsigned short)gOv002_Battle.f1c, 1, 0);
            gOv002_Battle.f8 = 0;
            data_ov002_022cf08c.battleStepState = 0;
            data_ov002_022cf08c.battleStep = 1;
            return 1;
        } else {
            gOv002_Battle.f8 = 0;
            data_ov002_022cf08c.battleStepState = 0;
            data_ov002_022cf08c.battleStep = 2;
            gOv002_Battle.f18 = 1;
            func_ov002_0229acd0(0xb, gOv002_Battle.f1c, 1 - gOv002_Battle.f0, -1);
            Ov002_QueueSetSlotFlag(gOv002_Battle.f0, gOv002_Battle.f1c, 0x15, 1);
            return 1;
        }
    }
    return 0;
}
