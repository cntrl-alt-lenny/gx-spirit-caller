#include "../game/ov002_command.h"

#include "../game/ov002_screen_command.h"
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandStartDuel(void) {
    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(1, 0, 0, 0);
        COMMAND_QUEUE.step += 1;
        return;
    }
    if (Ov002_IsScreenCommandBusy(1) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
