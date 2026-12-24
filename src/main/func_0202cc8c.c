/* func_0202cc8c: write `r0` to data->f_28, set data->f_2c = 1. */

extern char gCardText[];

void func_0202cc8c(int v) {
    *(int *)(gCardText + 0x28) = v;
    *(int *)(gCardText + 0x2c) = 1;
}
