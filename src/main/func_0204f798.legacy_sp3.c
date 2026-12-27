/* func_0204f798 -> src/main/func_0204f798.legacy_sp3.c (mwcc 1.2/sp4: push{lr}+sub sp,#4+pop{pc}) */
extern void *data_0219dc84;
extern unsigned char data_0219dc8c;   /* 2 bytes cleared at +0,+1 */
extern void *data_0219dc90;
extern void func_02049900(void *);
extern void Dwc_FreeMemory(int, void *, int);
extern void func_0204b370(void);

void func_0204f798(void) {
    func_02049900(0);
    if (data_0219dc90 != 0) {
        Dwc_FreeMemory(4, /*r1 leftover*/ data_0219dc90, 0);
        data_0219dc90 = 0;
    }
    func_0204b370();
    if (data_0219dc84 != 0) {
        Dwc_FreeMemory(4, data_0219dc84, 0);
        data_0219dc84 = 0;
    }
    (&data_0219dc8c)[0] = 0;
    (&data_0219dc8c)[1] = 0;
}
