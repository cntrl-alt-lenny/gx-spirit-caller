/* func_02046e14: guard on Dwc_HasError()==0 and gDwcControl->f24==3,
 * then write 3 fields into *gDwcControl (each a fresh reload of the
 * global — see Dwc_SetSessionState.c's documented convention: writing
 * `gDwcControl->field` as separate statements, not cached in a
 * local, reproduces one fresh load per statement), then dispatch via
 * func_02051310.
 *
 *     mov r7,r0; mov r6,r1; mov r5,r2; mov r4,r3
 *     if (Dwc_HasError() != 0) return 0;
 *     if (gDwcControl->f24 != 3) return 0;
 *     func_02046788();
 *     gDwcControl->f88 = a1;
 *     gDwcControl->f8c = a2;
 *     gDwcControl->f2c = 0;
 *     Dwc_SetSessionState();
 *     func_02051310((a0-1)&0xff, func_020461ac, 0, a3, a4);
 *     return 1;
 */

typedef struct {
    char _pad0[0x24];
    int f24;
    char _pad1[4];
    unsigned char f2c;
    char _pad2[0x88 - 0x2d];
    int f88;
    int f8c;
} Ctx02046e80;

extern Ctx02046e80 *gDwcControl;
extern int Dwc_HasError(void);
extern void func_02046788(void);
extern void Dwc_SetSessionState(int arg);
extern void func_020461ac(int a, int b, int c, int d, int e);
extern void func_02051310(int a, void (*cb)(int a, int b, int c, int d, int e), int c, int d, int e);

int func_02046e14(int a0, int a1, int a2, int a3, int a4) {
    if (Dwc_HasError() != 0) goto fail;
    if (gDwcControl->f24 == 3) goto success;

fail:
    return 0;

success:
    func_02046788();
    gDwcControl->f88 = a1;
    gDwcControl->f8c = a2;
    gDwcControl->f2c = 0;
    Dwc_SetSessionState(5);

    func_02051310((a0 - 1) & 0xff, func_020461ac, 0, a3, a4);
    return 1;
}
