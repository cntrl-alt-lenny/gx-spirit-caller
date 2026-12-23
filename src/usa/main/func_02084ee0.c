/* func_02084ee0: spin while data_021a4744 is non-zero. */

extern volatile int data_021a4744;

void func_02084ee0(void) {
    while (data_021a4744 != 0) { }
}
