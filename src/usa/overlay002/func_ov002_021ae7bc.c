#include "../game/ov002_duel.h"

typedef struct { int f0, f4, f8, fc, f10; } Config;

extern char data_ov002_022cd670[], data_ov002_022cd778[];
extern Config data_ov002_022cd65c;

extern int data_ov002_022cd664[];
extern void func_ov002_021ae6d8(void);
extern void func_ov002_021ba754(int side, void *deck);
extern void func_ov002_021ba150(int side);
extern int func_ov002_0229acd0(int command, ...);
extern void func_ov002_021b077c(int a);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_021ae7bc(void) {
    func_ov002_021ae6d8();
    data_ov002_022cf08c.players[0].lifePoints = 8000;
    data_ov002_022cf08c.players[1].lifePoints = 8000;
    func_ov002_021ba754(0, data_ov002_022cd670);
    func_ov002_021ba754(1, data_ov002_022cd778);
    data_ov002_022cf08c.randomSeed = data_ov002_022cd65c.f0;
    func_ov002_021ba150(data_ov002_022cd65c.f10);
    func_ov002_021ba150(1 - data_ov002_022cd65c.f10);
    func_ov002_0229acd0(13, 0, data_ov002_022cf08c.players[0].lifePoints, 0);
    func_ov002_0229acd0(13, 1, data_ov002_022cf08c.players[1].lifePoints, 0);
    func_ov002_0229acd0(20, 0, 13, 0);
    func_ov002_0229acd0(20, 1, 13, 0);
    func_ov002_0229acd0(20, 0, 12, 0);
    func_ov002_0229acd0(20, 1, 12, 0);
    data_ov002_022cf08c.turnPlayer = data_ov002_022cd65c.f10;
    data_ov002_022cf08c.timeUpTurn = 0xffff;
    if (data_ov002_022cd65c.f8 == 3) {
        func_ov002_021b077c(0);
    } else if (data_ov002_022cf08c.linked == 0 || data_ov002_022cd664[data_ov002_022cd65c.f10] != 2) {
        func_ov002_021d46ac(1, 0, 0, 0);
        func_ov002_021d46ac((data_ov002_022cf08c.turnPlayer ? 0x8000 : 0) | 0x55, 0, 5, 0);
        func_ov002_021d46ac(((1 - data_ov002_022cf08c.turnPlayer) ? 0x8000 : 0) | 0x55, 0, 5, 0);
    }
    return 1;
}
