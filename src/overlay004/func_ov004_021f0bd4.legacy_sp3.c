#include "ov004_setup_address.h"

extern const UiRect data_ov004_02209a50;        /* the whole screen */
extern const UiArea data_ov004_022095f0;        /* an item in the first row */
extern const UiArea data_ov004_02209600;        /* "yes" in the first row */
extern const UiArea data_ov004_022095f8;        /* "no" in the first row */
extern const u8 data_ov004_02209608[];          /* item of each line of the list */
extern const UiRect data_ov004_022096a8[3];     /* the buttons around the list */

extern int func_0208bde0(int dividend, int divisor);

/* The item touched with the stylus. */
int func_ov004_021f0bd4(void) {
    UiArea area;
    int line;
    int i;

    if (!func_ov004_021ffc50(&data_ov004_02209a50)) {
        return ADDRESS_ITEM_NONE;
    }
    line = func_0208bde0(data_ov004_02293bd0, ADDRESS_ROW_HEIGHT);
    area = data_ov004_022095f0;
    for (i = 0; i < ADDRESS_ROWS; i++) {
        if (line != 2 && line != 6) {
            if (func_ov004_021ffb30(&area)) {
                return data_ov004_02209608[line];
            }
        }
        area.y += ADDRESS_ROW_HEIGHT;
        line++;
    }
    line = func_0208bde0(data_ov004_02293bd0, ADDRESS_ROW_HEIGHT);
    for (i = 0; i < ADDRESS_ROWS; i++) {
        if (line == 2) {
            area = data_ov004_02209600;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ffb30(&area)) {
                return ADDRESS_ITEM_AUTO_ADDRESS;
            }
            area = data_ov004_022095f8;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ffb30(&area)) {
                return ADDRESS_ITEM_AUTO_ADDRESS + 1;
            }
            break;
        }
        line++;
    }
    line = func_0208bde0(data_ov004_02293bd0, ADDRESS_ROW_HEIGHT);
    for (i = 0; i < ADDRESS_ROWS; i++) {
        if (line == 6) {
            area = data_ov004_02209600;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ffb30(&area)) {
                return ADDRESS_ITEM_AUTO_DNS;
            }
            area = data_ov004_022095f8;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ffb30(&area)) {
                return ADDRESS_ITEM_AUTO_DNS + 1;
            }
            break;
        }
        line++;
    }
    for (i = 0; i < 3; i++) {
        if (func_ov004_021ffc50(&data_ov004_022096a8[i])) {
            return ADDRESS_ITEM_TOP_BUTTON + i;
        }
    }
    return ADDRESS_ITEM_NONE;
}
