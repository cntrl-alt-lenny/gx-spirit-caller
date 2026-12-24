/* func_0202cc38: write `r0` to data->f_28, set data->f_2c = 1. */

extern char gCardText[];

void func_0202cc38(int v) {
    *(int *)(gCardText + 0x28) = v;
    *(int *)(gCardText + 0x2c) = 1;
}
