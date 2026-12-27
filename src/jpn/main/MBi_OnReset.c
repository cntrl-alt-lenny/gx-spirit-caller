extern int MBi_CallReset(void);

void MBi_OnReset(void *p) {
    MBi_CallReset();
}
