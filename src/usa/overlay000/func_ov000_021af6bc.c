/* func_ov000_021af6bc: clone of func_ov000_021af694 with OR mask 0x14000000. */

typedef struct {
    char         _pad0[0x28];
    unsigned int f_28;
    unsigned int f_2c;
} state_ov000_021af7a8_t;

extern state_ov000_021af7a8_t data_ov000_021c74ac;

void func_ov000_021af6bc(void) {
    data_ov000_021c74ac.f_28 &= ~0xff0u;
    data_ov000_021c74ac.f_2c = (data_ov000_021c74ac.f_2c & ~0x3c000000u) | 0x14000000u;
}
