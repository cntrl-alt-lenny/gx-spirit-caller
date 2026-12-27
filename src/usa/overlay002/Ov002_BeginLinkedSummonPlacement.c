#include "../game/ov002_summon.h"

void Ov002_BeginLinkedSummonPlacement(void) {
    SUMMON.phase = 0;
    SUMMON.part1 = 0;
    SUMMON.part2 = 0;
    SUMMON.part3 = 0;
    SUMMON.placingSummon = 1;
    SUMMON.linkedPlacement = 1;
}
