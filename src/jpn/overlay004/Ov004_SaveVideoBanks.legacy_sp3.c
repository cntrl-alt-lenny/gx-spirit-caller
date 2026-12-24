#include "ov004_wifi.h"

/* Take the banks away from one use, and return which they were. */
extern int func_0208cc68(void);
extern int func_0208cc54(void);
extern int func_0208cc30(void);
extern int func_0208cc0c(void);
extern int func_0208cbf8(void);
extern int func_0208cbe4(void);
extern int func_0208cbd0(void);
extern int func_0208cb94(void);
extern int func_0208cb80(void);
extern int func_0208cb58(void);
extern int func_0208cb30(void);
extern int func_0208cbbc(void);
extern int func_0208cba8(void);
extern void GX_SetBankForARM7(int banks);

void Ov004_SaveVideoBanks(void) {
    gOv004_OldVideoBanks.bg = func_0208cc68();
    gOv004_OldVideoBanks.obj = func_0208cc54();
    gOv004_OldVideoBanks.bgExtPltt = func_0208cc30();
    gOv004_OldVideoBanks.objExtPltt = func_0208cc0c();
    gOv004_OldVideoBanks.tex = func_0208cbf8();
    gOv004_OldVideoBanks.texPltt = func_0208cbe4();
    gOv004_OldVideoBanks.clearImage = func_0208cbd0();
    gOv004_OldVideoBanks.subBg = func_0208cb94();
    gOv004_OldVideoBanks.subObj = func_0208cb80();
    gOv004_OldVideoBanks.subBgExtPltt = func_0208cb58();
    gOv004_OldVideoBanks.subObjExtPltt = func_0208cb30();
    gOv004_OldVideoBanks.arm7 = func_0208cbbc();
    gOv004_OldVideoBanks.lcdc = func_0208cba8();
    GX_SetBankForARM7(gOv004_OldVideoBanks.arm7);
    Ov004_ClearVideoMemory();
}
