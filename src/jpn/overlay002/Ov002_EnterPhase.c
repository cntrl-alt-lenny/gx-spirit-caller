#include "../game/ov002_command.h"

extern void Ov002_ExpirePhaseLinks(void);
extern void func_ov002_021b29d4(void);
extern int Ov002_StartScreenCommand(int command, int args, int c, int d);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_EnterPhase(int phase) {
    int player = COMMAND_PLAYER;
    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(4, player, phase, 0);
        DUEL.phase = phase;
        Ov002_ExpirePhaseLinks();
        func_ov002_021b29d4();
        COMMAND_QUEUE.step++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(4) != 0) {
        return;
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
