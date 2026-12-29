#include "../game/ov002_command.h"

extern void Ov002_RefreshBattleStats(int apply);
extern void Ov002_CalculateLiveBattleDamage(int apply);
#include "../game/ov002_screen_command.h"
extern int Ov002_IsScreenCommandBusy(int screen);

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
