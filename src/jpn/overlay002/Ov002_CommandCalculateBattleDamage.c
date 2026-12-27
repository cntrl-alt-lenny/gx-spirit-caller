#include "../game/ov002_command.h"

extern void Ov002_RefreshBattleStats(int apply);
extern void Ov002_CalculateLiveBattleDamage(int apply);

void Ov002_CommandCalculateBattleDamage(void) {
    Ov002_RefreshBattleStats(0);
    Ov002_CalculateLiveBattleDamage(0);
    COMMAND_QUEUE.active = 0;
}
