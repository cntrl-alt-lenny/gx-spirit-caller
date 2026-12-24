/* func_020a5784: returns 1 iff `*data_021a9840` is non-zero.
 * Same shape as Dwc_HasError on a different data global.
 */

extern int data_021a9840;

int func_020a5784(void) {
    return data_021a9840 != 0;
}
