#include "ov004_wifi.h"

struct Byte {
    unsigned char value;
};

extern struct Byte data_ov004_022094b0;

void func_ov004_021ec91c(void) {
    struct Byte b = data_ov004_022094b0;
    func_ov004_021f7178(data_ov004_02293bb4->map, b.value, b.value);
}
