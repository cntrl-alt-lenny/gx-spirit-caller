#include "ov004_wifi.h"

struct Byte {
    unsigned char value;
};

extern struct Byte data_ov004_02209250;

void func_ov004_021ec6bc(void) {
    struct Byte b = data_ov004_02209250;
    func_ov004_021f6f18(data_ov004_02293954->map, b.value, b.value);
}
