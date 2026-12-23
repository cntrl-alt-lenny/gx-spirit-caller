/* Reset the duel configuration, then run the start-up script. */
#include "game/ov002_duel.h"

struct Config { int mode; int first; int player[2]; int turn; char rest[0x218]; };
extern struct Config data_ov002_022cd73c;

extern void func_ov002_021ae7b8(void);
extern void func_ov002_021af5a0(char *script);

int func_ov002_021aea7c(char *script) {
    func_ov002_021ae7b8();
    data_ov002_022cf16c.duelKind = 3;
    data_ov002_022cd73c.mode = 0;
    data_ov002_022cd73c.first = 0;
    data_ov002_022cd73c.player[data_ov002_022cd73c.first] = 0;
    data_ov002_022cd73c.player[data_ov002_022cd73c.first ^ 1] = 1;
    data_ov002_022cd73c.turn = data_ov002_022cd73c.first;
    data_ov002_022cf16c.turnCount = 9;
    data_ov002_022cf16c.timeUpTurn = 0xffff;
    data_ov002_022cf16c.randomSeed = data_ov002_022cd73c.mode;
    func_ov002_021af5a0(script);
    return 1;
}
