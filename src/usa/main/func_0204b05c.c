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
        return DwcMatch_GetWork()->unk2e8 & ~1;
    }

    i = 1;
    count = DwcMatch_GetWork()->count;
    if (count >= 1) {
        do {
            int shift = DwcMatch_GetWork()->unk2c8[i];
            i++;
            result |= (1 << shift);
        } while (i <= DwcMatch_GetWork()->count);
    }
    return result;
}
