#include "../game/ov002_command.h"

extern int Ov002_NextDuelRandom15(void);
#include "../game/ov002_screen_command.h"
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowDieRoll(void) {
    int player = COMMAND_PLAYER;
    int source = COMMAND.a;
    int roll = COMMAND.b;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_NextDuelRandom15();
        Ov002_StartScreenCommand(0x38, player, source, roll);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x38) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
