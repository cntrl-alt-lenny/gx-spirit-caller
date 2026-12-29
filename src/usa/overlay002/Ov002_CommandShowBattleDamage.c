#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandShowBattleDamage(void) {
    int firstAmount = COMMAND.a;
    int secondAmount = COMMAND.b;
    int firstFlags = COMMAND.c & 0xff;
    int secondFlags = COMMAND.c >> 8;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_RefreshBattleStats(0);
        Ov002_CalculateLiveBattleDamage(0);
        Ov002_StartScreenCommand(12, firstAmount, secondAmount,
                (unsigned short)((unsigned char)firstFlags | ((unsigned char)secondFlags << 8)));
        COMMAND_QUEUE.step++;
    }
    if (Ov002_IsScreenCommandBusy(12) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
