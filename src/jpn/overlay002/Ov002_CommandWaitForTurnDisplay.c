#include "../game/ov002_command.h"

extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_SetDuelRecord(int id, int value);

/* Screen 5 starts in the turn change command. */
void Ov002_CommandWaitForTurnDisplay(void) {
    if (Ov002_IsScreenCommandBusy(5) != 0) {
        return;
    }
    Ov002_SetDuelRecord(10, 0);
    COMMAND_QUEUE.active = 0;
}
