/* func_0204f724 -> src/main/func_0204f724.legacy_sp3.c (mwcc 1.2/sp4: push{lr}+sub sp,#4+pop{pc}) */
extern void *data_0219dba4;
extern unsigned char data_0219dbac;   /* 2 bytes cleared at +0,+1 */
extern void *data_0219dbb0;
extern void func_0204988c(void *);
extern void Dwc_FreeMemory(int, void *, int);
extern void func_0204b2fc(void);

void func_0204f724(void) {
    func_0204988c(0);
    if (data_0219dbb0 != 0) {
        Dwc_FreeMemory(4, /*r1 leftover*/ data_0219dbb0, 0);
        data_0219dbb0 = 0;
    }
    func_0204b2fc();
    if (data_0219dba4 != 0) {
        Dwc_FreeMemory(4, data_0219dba4, 0);
        data_0219dba4 = 0;
    }
    (&data_0219dbac)[0] = 0;
    (&data_0219dbac)[1] = 0;
}
