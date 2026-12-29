#include "../game/ov002_chain_state.h"
#include "../game/ov002_list.h"

int Ov002_CanMakeCardListLevelSum(int n, int target) {
    unsigned short v;

    for (; n >= 0; n--) {
        v = gOv002_Chain.extraTargets[(gOv002_Chain.nextExtraTarget + n) & 0x7f];
        if (v < target) {
            if (n != 0 && Ov002_CanMakeCardListLevelSum(n - 1, target - v) != 0) {
                return 1;
            }
        } else if (v == target) {
            return 1;
        }
    }
    return target == 0;
}
