#include "game/ov002_summon_rules.h"

/* Whether nothing forbids the player to Special Summon; no card is left out of the tests. */
int Ov002_CanSpecialSummon(int player) {
    return Ov002_CanSpecialSummonExceptSource(player, 0);
}
