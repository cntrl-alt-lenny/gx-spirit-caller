#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_SetDuelRecord(int id, int value);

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
