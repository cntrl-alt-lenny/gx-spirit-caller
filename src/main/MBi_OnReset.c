/* MBi_OnReset: minimal pass-through thunk to MBi_CallReset. */

extern void MBi_CallReset(void *p);

void MBi_OnReset(void *p) {
    MBi_CallReset(p);
}
