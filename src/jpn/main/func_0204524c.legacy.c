/* Clear both values unless the stored error type is 9. */
extern int data_0219d9e0;
extern int data_0219d9e4;

void func_0204524c(void) {
    if (data_0219d9e0 != 9) {
        data_0219d9e0 = 0;
        data_0219d9e4 = 0;
    }
}
