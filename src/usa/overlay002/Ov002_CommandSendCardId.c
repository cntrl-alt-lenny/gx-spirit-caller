#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandSendCardId(void) {
    Ov002_StartScreenCommand(54, COMMAND.a, 0, 0);
    COMMAND_QUEUE.active = 0;
}
