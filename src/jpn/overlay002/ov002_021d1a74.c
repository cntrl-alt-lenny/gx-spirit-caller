#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"

/* The marker search looks for this command and its first argument. */
void Ov002_CommandMarkPosition(void) {
    COMMAND_QUEUE.active = 0;
}
