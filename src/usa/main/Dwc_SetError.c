/* Leave both values alone if the stored error type is 9. */
extern int data_0219d9e0;
extern int data_0219d9e4;

void Dwc_SetError(int a0, int a1) {
    if (data_0219d9e0 != 9) {
        data_0219d9e0 = a0;
        data_0219d9e4 = a1;
    }
}
