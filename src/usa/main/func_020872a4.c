/* func_020872a4: clear bits in `*data_021a4770` matching the bit-mask in arg. */

extern unsigned int data_021a4770;

void func_020872a4(unsigned int mask) {
    data_021a4770 &= ~mask;
}
