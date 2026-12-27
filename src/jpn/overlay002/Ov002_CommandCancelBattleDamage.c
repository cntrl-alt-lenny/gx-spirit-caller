#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"

extern Ov002BattleDamage gOv002_BattleDamage[];
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandCancelBattleDamage(void) {
    int player = COMMAND_PLAYER;
    int i;
    char *cursor = (char *)&BATTLE;

    for (i = 0; i < 2; i++, cursor += sizeof(Ov002BattleDamage)) {
        if (player == ((Ov002Battle *)cursor)->damage[0].target) {
            gOv002_BattleDamage[i].amount = 0;
            goto done;
        }
    }
done:
    Ov002_StartScreenCommand(15, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
