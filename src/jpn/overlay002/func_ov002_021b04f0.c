#include "../game/ov002_duel.h"

struct Global { int a,b; };
struct Queue { char pad[0x808]; int count; };
struct Flags { char pad[0x300]; unsigned int ready:1; unsigned int other:31; };

extern struct Global data_ov002_022cd65c;
extern int data_ov002_022cd664[];

extern struct Queue data_ov002_022ce870;
extern struct Flags data_ov002_022cd888;
/* Original caller sets no arguments for this four-argument forwarding thunk. */
extern int func_ov002_021ae6c8();
extern int func_ov002_021ae674(void);
extern void func_ov002_021b1378(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_021b04f0(void) {
    int player = data_ov002_022cd65c.b;
    if (func_ov002_021ae6c8()) return 0;
    switch (data_ov002_022cf08c.stepState) {
    case 0:
        if (data_ov002_022cf08c.linked != 0 && data_ov002_022cd664[data_ov002_022cf08c.turnPlayer] == 2) {
            data_ov002_022cf08c.stepState = 2;
            return 0;
        }
        if (data_ov002_022cf08c.players[0].result == 3 || data_ov002_022cf08c.players[1].result == 3)
            func_ov002_021d46ac(((data_ov002_022cf08c.players[player & 1].result == 3 ? player : 1-player) ? 0x8000 : 0) | 6,0,0,0);
        if (data_ov002_022cf08c.players[0].result == 4 || data_ov002_022cf08c.players[1].result == 4)
            func_ov002_021d46ac(((data_ov002_022cf08c.players[player & 1].result == 4 ? player : 1-player) ? 0x8000 : 0) | 7,0,0,0);
        if (data_ov002_022cf08c.players[0].result == 7 || data_ov002_022cf08c.players[1].result == 7)
            func_ov002_021d46ac(((data_ov002_022cf08c.players[player & 1].result == 7 ? player : 1-player) ? 0x8000 : 0) | 8,0,0,0);
        func_ov002_021d46ac((player ? 0x8000 : 0) | 5, data_ov002_022cf08c.winner, data_ov002_022cf08c.players[0].result, data_ov002_022cf08c.players[1].result);
        data_ov002_022cf08c.stepState++;
        break;
    case 1:
        if (data_ov002_022ce870.count == 0) {
            if (data_ov002_022cf08c.linked != 0)
                func_ov002_021b1378(2, (unsigned short)data_ov002_022cf08c.winner, 0, 0);
            func_ov002_021ae674();
            data_ov002_022cf08c.stepState++;
        }
        break;
    case 2:
        if (data_ov002_022cf08c.linked == 0 || data_ov002_022cd888.ready) return 1;
        break;
    }
    return 0;
}
