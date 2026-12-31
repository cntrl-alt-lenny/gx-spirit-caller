#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

/* Screen 0x40 falls through in EUR. Screen 8 still runs. */
void Ov002_CommandSendSummonNotice(void) {
    int player = COMMAND_PLAYER;
    int state = COMMAND_QUEUE.step;
    int cardId = COMMAND.a;
    int position = COMMAND.b;
    int summonCode = COMMAND.c;

    if (state == 0) {
        Ov002_StartScreenCommand(0x40, player, cardId,
                (unsigned short)((unsigned char)summonCode | ((unsigned char)position << 8)));
        COMMAND_QUEUE.step++;
    }
    if (Ov002_IsScreenCommandBusy(0x40) == 0) {
        Ov002_StartScreenCommand(8, 0, 0, 0);
        COMMAND_QUEUE.active = 0;
    }
}
