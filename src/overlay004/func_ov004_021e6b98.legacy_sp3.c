/* func_ov004_021e6b98: stylus release on the on-screen number pad. The key
 * under the stylus is pressed only if it is the one first touched. */

#include "ov004_wifi.h"

extern const u8 data_ov004_022092e0[];
extern const u8 data_ov004_022092e4[];
extern const Point data_ov004_022092e8;
extern const Point data_ov004_022092f0;
extern const Point data_ov004_022092f4;
extern const Point data_ov004_02209318[];
extern const Point data_ov004_02209320[];
extern const u8 data_ov004_02209328[];
extern const Point data_ov004_02209350[];
extern const Rect data_ov004_02209a50;

extern void func_ov004_021e63a0(void);
extern int func_ov004_021ffb78(const Rect *rect);

void func_ov004_021e6b98(void) {
    Rect rect;
    int i;

    data_ov004_02293b20->pressed = 0;
    if (!func_ov004_021ffb78(&data_ov004_02209a50)) {
        return;
    }

    for (i = 0; i < 10; i++) {
        func_ov004_021ff510(&data_ov004_02209350[i], &data_ov004_022092e8, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b20->touched != i) {
                return;
            }
            data_ov004_02293b20->pressed = data_ov004_02209328[i];
            data_ov004_02293b20->cursor = i;
            func_ov004_021e63a0();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209318[i], &data_ov004_022092f0, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b20->touched != i + 10) {
                return;
            }
            data_ov004_02293b20->pressed = data_ov004_022092e4[i];
            data_ov004_02293b20->cursor = i + 10;
            func_ov004_021e63a0();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209320[i], &data_ov004_022092f4, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b20->touched != i + 12) {
                return;
            }
            data_ov004_02293b20->pressed = data_ov004_022092e0[i];
            data_ov004_02293b20->cursor = i + 12;
            func_ov004_021e63a0();
            return;
        }
    }
}
