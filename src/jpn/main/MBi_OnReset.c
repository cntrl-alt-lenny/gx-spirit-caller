/* MBi_OnReset: minimal pass-through thunk to MBi_CallReset. */

extern int MBi_CallReset(void);

void MBi_OnReset(void *p) {
    MBi_CallReset();
}
