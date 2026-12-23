/* Ov015_SelectVramBank: VRAM-bank selector — dispatch the 8 bank-setup helpers by
 * selector, returning the chosen helper's result (0 for out-of-range). One of a
 * 2-member family differing only in the 8 dispatched helpers (ov015_core.h). */
extern int func_0208de78(void);
extern int func_0208de24(void);
extern int func_0208ddac(void);
extern int func_0208dd04(void);
extern int Vram_GetBankBaseCD(void);
extern int Vram_GetBankBaseE(void);
extern int func_0208dd64(void);
extern int func_0208dcb4(void);
int Ov015_SelectVramBank(int sel) {
    switch (sel) {
    case 0:
        return func_0208de78();
    case 1:
        return func_0208de24();
    case 2:
        return func_0208ddac();
    case 3:
        return func_0208dd04();
    case 4:
        return Vram_GetBankBaseCD();
    case 5:
        return Vram_GetBankBaseE();
    case 6:
        return func_0208dd64();
    case 7:
        return func_0208dcb4();
    default:
        return 0;
    }
}
