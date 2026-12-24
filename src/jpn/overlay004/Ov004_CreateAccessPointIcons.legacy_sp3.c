#include "ov004_wifi.h"

#define OAM_CHAR_MASK 0x3ff

extern const u8 gOv004_SecurityCells[SECURITY_KINDS];    /* cells of the padlocks */
extern const u8 gOv004_SignalLevelCells[SIGNAL_LEVELS];     /* cells of the signal bars */

/* Makes the padlock and the signal bars of each row, and notes the first
 * character of each of their pictures. */
void Ov004_CreateAccessPointIcons(void) {
    const u8 *cells;
    u32 i;
    int row;
    int count = gOv004_AccessPoints->visibleCount;

    if (count > NETWORK_ROWS) {
        count = NETWORK_ROWS;
    }
    for (row = 0; row < count; row++) {
        gOv004_AccessPoints->security[row] =
            Ov004_CreateCellEntry(UI_BOTTOM, gOv004_SecurityCells[0]);
        gOv004_AccessPoints->signal[row] =
            Ov004_CreateCellEntry(UI_BOTTOM, gOv004_SignalLevelCells[0]);
    }
    cells = gOv004_SecurityCells;
    for (i = 0; i < SECURITY_KINDS; i++) {
        Ov004_CopyCell(UI_BOTTOM, *cells, gOv004_AccessPoints->security[0]);
        gOv004_AccessPoints->securityChars[i] =
            gOv004_AccessPoints->security[0]->attr2 & OAM_CHAR_MASK;
        cells++;
    }
    cells = gOv004_SignalLevelCells;
    for (i = 0; i < SIGNAL_LEVELS; i++) {
        Ov004_CopyCell(UI_BOTTOM, *cells, gOv004_AccessPoints->signal[0]);
        gOv004_AccessPoints->signalChars[i] = gOv004_AccessPoints->signal[0]->attr2 & OAM_CHAR_MASK;
        cells++;
    }
    for (row = 0; row < count; row++) {
        gOv004_AccessPoints->security[row]->attr2 =
            gOv004_AccessPoints->security[row]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
        gOv004_AccessPoints->signal[row]->attr2 =
            gOv004_AccessPoints->signal[row]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
    }
}
