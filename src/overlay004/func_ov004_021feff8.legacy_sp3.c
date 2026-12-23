#include "ov004_wifi.h"

extern void func_ov004_021ff024(BgText *text);

void func_ov004_021feff8(int which) {
    func_ov004_021ff024(&data_ov004_02293c84->bgText[which]);
}
