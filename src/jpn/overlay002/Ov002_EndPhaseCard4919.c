#include "../game/ov002_end_phase.h"
#include "../game/ov002_leave_field.h"

int Ov002_EndPhaseCard4919(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, 0x1337);
}
