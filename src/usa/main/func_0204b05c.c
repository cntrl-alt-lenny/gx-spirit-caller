/* func_0204b05c: with arg!=0, return a masked status word from the
 * global context singleton; with arg==0, OR together a bitmask built
 * from a per-slot shift table over the singleton's active count. */
#include "../game/match_record.h"

int func_0204b05c(int a0) {
    int i;
    int result;
    int count;

    result = 0;
    if (a0 != 0) {
        return func_0204987c()->unk2e8 & ~1;
    }

    i = 1;
    count = func_0204987c()->count;
    if (count >= 1) {
        do {
            int shift = func_0204987c()->unk2c8[i];
            i++;
            result |= (1 << shift);
        } while (i <= func_0204987c()->count);
    }
    return result;
}
