/* func_ov004_02200844: put back the VRAM bank assignment that
 * func_ov004_02200980 saved, then clear blending and BG scroll on both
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

extern struct SavedBanks data_ov004_02293cb8;

extern int func_0208cd50(void);
extern int func_0208cd3c(void);
extern int func_0208cc7c(void);
extern int func_0208cc68(void);

extern void GX_SetBankForClearImage(int v);

void func_ov004_02200844(void)
{
    func_0208cd50();
    func_0208cd3c();
    func_0208cc7c();
    func_0208cc68();
    func_ov004_022007b8();

    GX_SetBankForBG(data_ov004_02293cb8.bg);
    GX_SetBankForOBJ(data_ov004_02293cb8.obj);
    GX_SetBankForBGExtPltt(data_ov004_02293cb8.bgExtPltt);
    GX_SetBankForOBJExtPltt(data_ov004_02293cb8.objExtPltt);
    GX_SetBankForTex(data_ov004_02293cb8.tex);
    GX_SetBankForTexPltt(data_ov004_02293cb8.texPltt);
    GX_SetBankForClearImage(data_ov004_02293cb8.clearImage);
    GX_SetBankForSubBG(data_ov004_02293cb8.subBg);
    GX_SetBankForSubOBJ(data_ov004_02293cb8.subObj);
    GX_SetBankForSubBGExtPltt(data_ov004_02293cb8.subBgExtPltt);
    GX_SetBankForSubOBJExtPltt(data_ov004_02293cb8.subObjExtPltt);
    GX_SetBankForLCDC(data_ov004_02293cb8.lcdc);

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
