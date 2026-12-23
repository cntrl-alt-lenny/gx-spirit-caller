/* func_02038544: unconditional clear of bit 3 in a global halfword;
 * if arg != 0, set the bit back. Void return.
 */

typedef struct {
    char            _pad[0x12];
    unsigned short  f_12;
} state_02038594_t;

extern state_02038594_t data_0219b200;

void func_02038544(int flag) {
    data_0219b200.f_12 &= ~0x8u;
    if (flag != 0) data_0219b200.f_12 |= 0x8u;
}
