#include "ov004_wifi.h"

/* Take the banks away from one use, and return which they were. */
extern int func_0208cd50(void);
extern int func_0208cd3c(void);
extern int func_0208cd18(void);
extern int func_0208ccf4(void);
extern int func_0208cce0(void);
extern int func_0208cccc(void);
extern int func_0208ccb8(void);
extern int func_0208cc7c(void);
extern int func_0208cc68(void);
extern int func_0208cc40(void);
extern int func_0208cc18(void);
extern int func_0208cca4(void);
extern int func_0208cc90(void);
extern void GX_SetBankForARM7(int banks);

void Ov004_SaveVideoBanks(void) {
    gOv004_OldVideoBanks.bg = func_0208cd50();
    gOv004_OldVideoBanks.obj = func_0208cd3c();
    gOv004_OldVideoBanks.bgExtPltt = func_0208cd18();
    gOv004_OldVideoBanks.objExtPltt = func_0208ccf4();
    gOv004_OldVideoBanks.tex = func_0208cce0();
    gOv004_OldVideoBanks.texPltt = func_0208cccc();
    gOv004_OldVideoBanks.clearImage = func_0208ccb8();
    gOv004_OldVideoBanks.subBg = func_0208cc7c();
    gOv004_OldVideoBanks.subObj = func_0208cc68();
    gOv004_OldVideoBanks.subBgExtPltt = func_0208cc40();
    gOv004_OldVideoBanks.subObjExtPltt = func_0208cc18();
    gOv004_OldVideoBanks.arm7 = func_0208cca4();
    gOv004_OldVideoBanks.lcdc = func_0208cc90();
    GX_SetBankForARM7(gOv004_OldVideoBanks.arm7);
    Ov004_ClearVideoMemory();
}
