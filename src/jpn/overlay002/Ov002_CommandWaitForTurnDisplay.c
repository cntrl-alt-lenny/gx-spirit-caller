#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_records.h"
#include "../game/ov002_screen.h"

/* Screen 5 starts in the turn change command. */
void Ov002_CommandWaitForTurnDisplay(void) {
    if (Ov002_IsScreenCommandBusy(5) != 0) {
        return;
    }
    Ov002_SetDuelRecord(10, 0);
    COMMAND_QUEUE.active = 0;
}
