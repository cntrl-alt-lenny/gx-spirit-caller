#include "ov004_wifi.h"

extern void func_02087dcc(void **handle, unsigned int trackMask, int pitch);

void func_ov004_021f8ba4(int mask, int value) {
    func_02087dcc(&data_ov004_02293c34->handle, mask, value);
}
