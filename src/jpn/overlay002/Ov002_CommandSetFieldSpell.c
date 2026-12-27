#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandSetFieldSpell(void) {
    DUEL.fieldSpell = COMMAND.a;
    if (COMMAND_QUEUE.step == 0) {
        COMMAND_QUEUE.step++;
        Ov002_StartScreenCommand(6, DUEL.fieldSpell, 0, 0);
        return;
    }
    if (Ov002_IsScreenCommandBusy(6) == 0) {
        Ov002_StartScreenCommand(0x24, 0, 0, 0);
        COMMAND_QUEUE.active = 0;
    }
}
