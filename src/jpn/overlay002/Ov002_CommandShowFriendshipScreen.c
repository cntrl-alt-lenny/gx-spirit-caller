#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_records.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

/* Yu-Jo Friendship uses two stages of screen 0x39. */
void Ov002_CommandShowFriendshipScreen(void) {
    int player = COMMAND_PLAYER;
    int step = COMMAND_QUEUE.step;
    u16 stage = COMMAND.a;

    if (step == 0) {
        Ov002_StartScreenCommand(0x39, player, stage, 0);
        COMMAND_QUEUE.step++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x39) != 0) {
        return;
    }
    if (stage != 0) {
        Ov002_SetDuelRecord(0x3e, 1);
    }
    COMMAND_QUEUE.active = 0;
}
