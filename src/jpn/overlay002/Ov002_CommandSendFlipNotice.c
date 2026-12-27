#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Sent before a flip effect. Screen 0x45 has no handler in EUR. */
void Ov002_CommandSendFlipNotice(void) {
    int player = COMMAND_PLAYER;
    int cardId = COMMAND.a;
    int battle = COMMAND.b;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(0x45, player, cardId, battle);
        COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
    }
    if (Ov002_IsScreenCommandBusy(0x45) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
