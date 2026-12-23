/* WMi_CheckInitialized: returns 3 iff `*data_021a8c48` (halfword) is zero, else 0.
 *
 * Two-target predicated mov pair — the bool value 3 is loaded only
 * on the equality branch, 0 otherwise. mwcc reuses the result reg
 * (r0) for both branches via predicated execution.
 */

extern unsigned short data_021a8c48;

int WMi_CheckInitialized(void) {
    if (data_021a8c48 != 0) return 0;
    return 3;
}
