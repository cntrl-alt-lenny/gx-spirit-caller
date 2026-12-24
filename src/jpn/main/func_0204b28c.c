/* func_0204b28c: find the lowest byte value (starting at 0, capped at
 * 0x20) not already present in the singleton's active slice of
 * arr_2c8[0..count]. */
#include "../game/match_record.h"

int func_0204b28c(void) {
    int inner;
    unsigned char outer;
    int frozen;
    int count;

    outer = 0;
    frozen = outer;

top:
    inner = frozen;
    count = DwcMatch_GetWork()->unk14;
    if (count < 0) {
        goto after_inner;
    }
inner_loop:
    if (outer == DwcMatch_GetWork()->unk2c8[inner]) {
        goto after_inner;
    }
    inner++;
    if (inner <= DwcMatch_GetWork()->unk14) {
        goto inner_loop;
    }
after_inner:
    if (inner > DwcMatch_GetWork()->unk14) {
        goto end;
    }
    outer = (outer + 1) & 0xff;
    if (outer < 0x20) {
        goto top;
    }
end:
    return outer;
}
