#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209230[];
extern const UiRectColumn data_ov004_02209232[];
extern const UiRectColumn data_ov004_02209234[];
extern const UiRectColumn data_ov004_02209236[];
extern unsigned char data_ov004_0229390c;

void func_ov004_021e9a64(int dir) {
    if (dir == 1) {
        data_ov004_0229390c = func_0208bca0(data_ov004_0229390c + 2, 3);
    } else {
        data_ov004_0229390c = func_0208bca0(data_ov004_0229390c + 1, 3);
    }
    func_ov004_021f8988(8);
    func_ov004_021e39e4(data_ov004_02209230[data_ov004_0229390c][0],
                        data_ov004_02209234[data_ov004_0229390c][0],
                        data_ov004_02209232[data_ov004_0229390c][0],
                        data_ov004_02209236[data_ov004_0229390c][0]);
}
