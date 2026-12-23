#include "ov004_wifi.h"

extern void func_02087ce4(void **handle, unsigned int trackMask, int pitch);

void func_ov004_021f8944(int mask, int value) {
    func_02087ce4(&data_ov004_022939d4->handle, mask, value);
}
