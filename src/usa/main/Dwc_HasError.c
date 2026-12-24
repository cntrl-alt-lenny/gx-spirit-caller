/* Dwc_HasError: returns 1 iff `*data_0219d9e0` is non-zero. */

extern int data_0219d9e0;

int Dwc_HasError(void) {
    return data_0219d9e0 != 0;
}
