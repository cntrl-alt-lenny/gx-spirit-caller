#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_records.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandShowChainLink(void) {
    int player = COMMAND_PLAYER;
    unsigned int area = COMMAND.a;
    unsigned int linkNumber = COMMAND.b;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(0x2e, player, area, linkNumber);
        Ov002_UpdateDuelRecordMax(0x25, linkNumber);
        COMMAND_QUEUE.step++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x2e) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
