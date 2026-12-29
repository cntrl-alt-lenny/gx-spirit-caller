#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

/* Screen 0x2f takes the link number during chain resolution. */
void Ov002_CommandShowResolvingLink(void) {
    int player = COMMAND_PLAYER;
    int step = COMMAND_QUEUE.step;
    u16 location = COMMAND.a;
    u16 linkNumber = COMMAND.b;

    if (step == 0) {
        Ov002_StartScreenCommand(0x2f, player, location, linkNumber);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x2f) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
