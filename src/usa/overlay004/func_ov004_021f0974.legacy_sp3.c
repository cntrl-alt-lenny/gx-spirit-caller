#include "ov004_wifi.h"

extern const UiArea data_ov004_02209390;        /* an item in the first row */
extern const UiArea data_ov004_022093a0;        /* "yes" in the first row */
extern const UiArea data_ov004_02209398;        /* "no" in the first row */
extern const u8 data_ov004_022093a8[];          /* item of each line of the list */
extern const UiRect data_ov004_02209448[3];     /* the buttons around the list */

/* The item touched with the stylus. */
int func_ov004_021f0974(void) {
    UiArea area;
    int line;
    int i;

    if (!func_ov004_021ff9f0(&data_ov004_022097f0)) {
        return ADDRESS_ITEM_NONE;
    }
    line = func_0208bcf8(data_ov004_02293970, ADDRESS_ROW_HEIGHT);
    area = data_ov004_02209390;
    for (i = 0; i < ADDRESS_ROWS; i++) {
        if (line != 2 && line != 6) {
            if (func_ov004_021ff8d0(&area)) {
                return data_ov004_022093a8[line];
            }
        }
        area.y += ADDRESS_ROW_HEIGHT;
        line++;
    }
    line = func_0208bcf8(data_ov004_02293970, ADDRESS_ROW_HEIGHT);
    for (i = 0; i < ADDRESS_ROWS; i++) {
        if (line == 2) {
            area = data_ov004_022093a0;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ff8d0(&area)) {
                return ADDRESS_ITEM_AUTO_ADDRESS;
            }
            area = data_ov004_02209398;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ff8d0(&area)) {
                return ADDRESS_ITEM_AUTO_ADDRESS + 1;
            }
            break;
        }
        line++;
    }
    line = func_0208bcf8(data_ov004_02293970, ADDRESS_ROW_HEIGHT);
    for (i = 0; i < ADDRESS_ROWS; i++) {
        if (line == 6) {
            area = data_ov004_022093a0;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ff8d0(&area)) {
                return ADDRESS_ITEM_AUTO_DNS;
            }
            area = data_ov004_02209398;
            area.y += i * ADDRESS_ROW_HEIGHT;
            if (func_ov004_021ff8d0(&area)) {
                return ADDRESS_ITEM_AUTO_DNS + 1;
            }
            break;
        }
        line++;
    }
    for (i = 0; i < 3; i++) {
        if (func_ov004_021ff9f0(&data_ov004_02209448[i])) {
            return ADDRESS_ITEM_TOP_BUTTON + i;
        }
    }
    return ADDRESS_ITEM_NONE;
}
