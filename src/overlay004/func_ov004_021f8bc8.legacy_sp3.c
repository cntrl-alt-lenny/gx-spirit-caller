#include "ov004_wifi.h"

typedef struct {
    char          _pad[0x41];
    unsigned char b_41;
} state_b41_t;

extern void func_02087ea0(state_b41_t **pp, unsigned char b);

void func_ov004_021f8bc8(unsigned char b) {
    func_02087ea0((state_b41_t **)&data_ov004_02293c34->handle, b);
}
