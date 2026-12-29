#include "../game/ov002_leave_field.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseCard6262(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, 0x1876);
}
