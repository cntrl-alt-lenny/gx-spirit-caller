#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"

/* Yes when the two players of the battle differ and both battling monsters are in attack
 * position. */
int Ov002_AiRepliesWithInjectionFairyLily(void) {
    int attacker = BATTLE.player;
    int defender = BATTLE.other;

    if (attacker == defender) {
        return 0;
    }
    if (SLOT(attacker, BATTLE.slot).battlePosition != 0) {
        return 0;
    }
    return SLOT(defender, BATTLE.otherSlot).battlePosition == 0;
}
