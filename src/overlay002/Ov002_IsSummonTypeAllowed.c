#include "game/ov002_summon_rules.h"

/* The callers pass the player and the monster type. Every type is allowed. */
int Ov002_IsSummonTypeAllowed(int unused0, int unused1) { return 1; }
