/* func_ov004_022005e4: put back the VRAM bank assignment that
 * func_ov004_02200720 saved, then clear blending and BG scroll on both
 * screens and call PM_SetLCDPower(1). */

#include "ov004_wifi.h"
#include <nitro/gx.h>
#include <nitro/pm.h>

struct SavedBanks {
    int bg;
    int obj;
    int bgExtPltt;
    int objExtPltt;
    int tex;
    int texPltt;
    int clearImage;
    int subBg;
    int subObj;
    int subBgExtPltt;
    int subObjExtPltt;
    int arm7;
    int lcdc;
};

extern struct SavedBanks data_ov004_02293a58;

extern int func_0208cc68(void);
extern int func_0208cc54(void);
extern int func_0208cb94(void);
extern int func_0208cb80(void);

extern void GX_SetBankForClearImage(int v);

void func_ov004_022005e4(void)
{
    func_0208cc68();
    func_0208cc54();
    func_0208cb94();
    func_0208cb80();
    func_ov004_02200558();

    GX_SetBankForBG(data_ov004_02293a58.bg);
    GX_SetBankForOBJ(data_ov004_02293a58.obj);
    GX_SetBankForBGExtPltt(data_ov004_02293a58.bgExtPltt);
    GX_SetBankForOBJExtPltt(data_ov004_02293a58.objExtPltt);
    GX_SetBankForTex(data_ov004_02293a58.tex);
    GX_SetBankForTexPltt(data_ov004_02293a58.texPltt);
    GX_SetBankForClearImage(data_ov004_02293a58.clearImage);
    GX_SetBankForSubBG(data_ov004_02293a58.subBg);
    GX_SetBankForSubOBJ(data_ov004_02293a58.subObj);
    GX_SetBankForSubBGExtPltt(data_ov004_02293a58.subBgExtPltt);
    GX_SetBankForSubOBJExtPltt(data_ov004_02293a58.subObjExtPltt);
    GX_SetBankForLCDC(data_ov004_02293a58.lcdc);

    *(volatile u16 *)0x04000050 = 0;
    *(volatile u16 *)0x04001050 = 0;
    *(volatile u32 *)0x04000010 = 0;
    *(volatile u32 *)0x04000014 = 0;
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u32 *)0x04001010 = 0;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u32 *)0x0400101c = 0;

    PM_SetLCDPower(1);
}
