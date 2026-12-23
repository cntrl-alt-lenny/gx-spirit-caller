/* func_02087240: clear bit `arg` in `data_021a4774`. */

extern unsigned int data_021a4774;

void func_02087240(int bit) {
    data_021a4774 &= ~(1u << bit);
}
