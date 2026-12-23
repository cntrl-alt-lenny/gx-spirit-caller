/* func_02092f9c: set bit `arg` in halfword at `data_021a65dc`. */

extern unsigned short data_021a65dc;

void func_02092f9c(int bit) {
    data_021a65dc |= (1u << bit);
}
