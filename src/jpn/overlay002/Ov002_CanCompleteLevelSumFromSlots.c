#include "../game/ov002_chain_state.h"
#include "../game/ov002_summon_materials.h"

int Ov002_CanCompleteLevelSumFromSlots(int a, int b)
{
    int i;
    for (i = a; i >= 0; i--) {
        int v = gOv002_Chain.extraTargets[(gOv002_Chain.nextExtraTarget + i) & 0x7f];
        if (v < b) {
            if (i != 0 && Ov002_CanCompleteLevelSumFromSlots(i - 1, b - v)) {
                return 1;
            }
        } else if (v == b) {
            return 1;
        }
    }
    return b == 0;
}
