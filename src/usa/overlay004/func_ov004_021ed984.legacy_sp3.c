#include "ov004_wifi.h"

#define OAM_CHAR_MASK 0x3ff

extern const u8 data_ov004_02209254[SECURITY_KINDS];    /* cells of the padlocks */
extern const u8 data_ov004_02209258[SIGNAL_LEVELS];     /* cells of the signal bars */

/* Makes the padlock and the signal bars of each row, and notes the first
 * character of each of their pictures. */
void func_ov004_021ed984(void) {
    const u8 *cells;
    u32 i;
    int row;
    int count = data_ov004_02293954->visibleCount;

    if (count > NETWORK_ROWS) {
        count = NETWORK_ROWS;
    }
    for (row = 0; row < count; row++) {
        data_ov004_02293954->security[row] = func_ov004_021fe590(0, data_ov004_02209254[0]);
        data_ov004_02293954->signal[row] = func_ov004_021fe590(0, data_ov004_02209258[0]);
    }
    cells = data_ov004_02209254;
    for (i = 0; i < SECURITY_KINDS; i++) {
        func_ov004_021fe5c8(0, *cells, data_ov004_02293954->security[0]);
        data_ov004_02293954->securityChars[i] =
            data_ov004_02293954->security[0]->attr2 & OAM_CHAR_MASK;
        cells++;
    }
    cells = data_ov004_02209258;
    for (i = 0; i < SIGNAL_LEVELS; i++) {
        func_ov004_021fe5c8(0, *cells, data_ov004_02293954->signal[0]);
        data_ov004_02293954->signalChars[i] =
            data_ov004_02293954->signal[0]->attr2 & OAM_CHAR_MASK;
        cells++;
    }
    for (row = 0; row < count; row++) {
        data_ov004_02293954->security[row]->attr2 =
            data_ov004_02293954->security[row]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
        data_ov004_02293954->signal[row]->attr2 =
            data_ov004_02293954->signal[row]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
    }
}
