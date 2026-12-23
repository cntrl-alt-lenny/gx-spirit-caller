#include "ov004_wifi.h"

typedef struct {
    char          _pad[0x41];
    unsigned char b_41;
} state_b41_t;

extern void func_02087db8(state_b41_t **pp, int b);

void func_ov004_021f8968(int b) {
    func_02087db8((state_b41_t **)&data_ov004_022939d4->handle, b);
}
