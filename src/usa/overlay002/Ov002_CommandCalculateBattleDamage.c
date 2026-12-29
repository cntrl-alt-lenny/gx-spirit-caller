#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"

void Ov002_CommandCalculateBattleDamage(void) {
    Ov002_RefreshBattleStats(0);
    Ov002_CalculateLiveBattleDamage(0);
    COMMAND_QUEUE.active = 0;
}
