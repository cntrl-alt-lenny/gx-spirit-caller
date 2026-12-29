#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandShowCardEffect(void) {
    int player = COMMAND_PLAYER;
    int cardId = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(0x43, player, cardId, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x43) != 0) {
            return;
        }
        Ov002_StartScreenCommand(0x20, (player & 1) | 0x20, cardId, 0);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x20) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
