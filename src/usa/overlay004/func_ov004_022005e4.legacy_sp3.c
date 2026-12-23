/* func_ov004_022005e4: put back the VRAM bank assignment that
 * func_ov004_02200720 saved, then clear blending and BG scroll on both
 * screens and call func_0209a970(1). */

#include "ov004_wifi.h"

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

extern void func_0208d944(int v);
extern void func_0208d7d8(int v);
extern void func_0208d6c4(int v);
extern void func_0208d60c(int v);
extern void func_0208d408(int v);
extern void func_0208d314(int v);
extern void func_0208d1d4(int v);
extern void func_0208d050(int v);
extern void func_0208cfd4(int v);
extern void func_0208cf48(int v);
extern void func_0208cebc(int v);
extern void func_0208d0fc(int a0);
extern int func_0209a970(int arg0);

void func_ov004_022005e4(void)
{
    func_0208cc68();
    func_0208cc54();
    func_0208cb94();
    func_0208cb80();
    func_ov004_02200558();

    func_0208d944(data_ov004_02293a58.bg);
    func_0208d7d8(data_ov004_02293a58.obj);
    func_0208d6c4(data_ov004_02293a58.bgExtPltt);
    func_0208d60c(data_ov004_02293a58.objExtPltt);
    func_0208d408(data_ov004_02293a58.tex);
    func_0208d314(data_ov004_02293a58.texPltt);
    func_0208d1d4(data_ov004_02293a58.clearImage);
    func_0208d050(data_ov004_02293a58.subBg);
    func_0208cfd4(data_ov004_02293a58.subObj);
    func_0208cf48(data_ov004_02293a58.subBgExtPltt);
    func_0208cebc(data_ov004_02293a58.subObjExtPltt);
    func_0208d0fc(data_ov004_02293a58.lcdc);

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

    func_0209a970(1);
}
