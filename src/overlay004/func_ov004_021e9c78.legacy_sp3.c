#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209490[];
extern const UiRectColumn data_ov004_02209492[];
extern const UiRectColumn data_ov004_02209494[];
extern const UiRectColumn data_ov004_02209496[];
extern unsigned char data_ov004_02293b6c;

void func_ov004_021e9c78(int dir) {
    if (dir == 1) {
        data_ov004_02293b6c = func_0208bd88(data_ov004_02293b6c + 2, 3);
    } else {
        data_ov004_02293b6c = func_0208bd88(data_ov004_02293b6c + 1, 3);
    }
    func_ov004_021f8be8(8);
    func_ov004_021e3bf8(data_ov004_02209490[data_ov004_02293b6c][0],
                        data_ov004_02209494[data_ov004_02293b6c][0],
                        data_ov004_02209492[data_ov004_02293b6c][0],
                        data_ov004_02209496[data_ov004_02293b6c][0]);
}
