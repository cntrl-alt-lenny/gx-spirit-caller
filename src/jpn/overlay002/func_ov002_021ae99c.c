/* Reset the duel configuration, then run the start-up script. */
#include "../game/ov002_duel.h"

struct Config { int mode; int first; int player[2]; int turn; char rest[0x218]; };
extern struct Config data_ov002_022cd65c;

extern void func_ov002_021ae6d8(void);
extern void func_ov002_021af4c0(char *script);

int func_ov002_021ae99c(char *script) {
    func_ov002_021ae6d8();
    data_ov002_022cf08c.duelKind = 3;
    data_ov002_022cd65c.mode = 0;
    data_ov002_022cd65c.first = 0;
    data_ov002_022cd65c.player[data_ov002_022cd65c.first] = 0;
    data_ov002_022cd65c.player[data_ov002_022cd65c.first ^ 1] = 1;
    data_ov002_022cd65c.turn = data_ov002_022cd65c.first;
    data_ov002_022cf08c.turnCount = 9;
    data_ov002_022cf08c.timeUpTurn = 0xffff;
    data_ov002_022cf08c.randomSeed = data_ov002_022cd65c.mode;
    func_ov002_021af4c0(script);
    return 1;
}
