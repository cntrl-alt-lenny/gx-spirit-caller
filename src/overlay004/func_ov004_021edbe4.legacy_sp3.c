#include "ov004_setup_ui.h"

#define NETWORK_ROWS 5
#define SECURITY_KINDS 3
#define SIGNAL_LEVELS 4
#define OAM_CHAR_MASK 0x3ff

/* The list of networks found. */
typedef struct {
    u32 reserved00[4];
    UiOam *security[NETWORK_ROWS];
    UiOam *signal[NETWORK_ROWS];
    u8 reserved38[10];
    u16 securityChars[SECURITY_KINDS];
    u16 signalChars[SIGNAL_LEVELS];
    u8 reserved50;
    u8 count;
} NetworkList;

extern NetworkList *data_ov004_02293bb4;
extern const u8 data_ov004_022094b4[SECURITY_KINDS];    /* cells of the padlocks */
extern const u8 data_ov004_022094b8[SIGNAL_LEVELS];     /* cells of the signal bars */

/* Makes the padlock and the signal bars of each row, and notes the first
 * character of each of their pictures. */
void func_ov004_021edbe4(void) {
    const u8 *cells;
    u32 i;
    int row;
    int count = data_ov004_02293bb4->count;

    if (count > NETWORK_ROWS) {
        count = NETWORK_ROWS;
    }
    for (row = 0; row < count; row++) {
        data_ov004_02293bb4->security[row] = func_ov004_021fe7f0(0, data_ov004_022094b4[0]);
        data_ov004_02293bb4->signal[row] = func_ov004_021fe7f0(0, data_ov004_022094b8[0]);
    }
    cells = data_ov004_022094b4;
    for (i = 0; i < SECURITY_KINDS; i++) {
        func_ov004_021fe828(0, *cells, data_ov004_02293bb4->security[0]);
        data_ov004_02293bb4->securityChars[i] =
            data_ov004_02293bb4->security[0]->attr2 & OAM_CHAR_MASK;
        cells++;
    }
    cells = data_ov004_022094b8;
    for (i = 0; i < SIGNAL_LEVELS; i++) {
        func_ov004_021fe828(0, *cells, data_ov004_02293bb4->signal[0]);
        data_ov004_02293bb4->signalChars[i] =
            data_ov004_02293bb4->signal[0]->attr2 & OAM_CHAR_MASK;
        cells++;
    }
    for (row = 0; row < count; row++) {
        data_ov004_02293bb4->security[row]->attr2 =
            data_ov004_02293bb4->security[row]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
        data_ov004_02293bb4->signal[row]->attr2 =
            data_ov004_02293bb4->signal[row]->attr2 & ~UI_OAM_PRIORITY_MASK |
            3 << UI_OAM_PRIORITY_SHIFT;
    }
}
