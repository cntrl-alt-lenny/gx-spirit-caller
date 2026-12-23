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
extern void GX_SetBankForARM7(int v);

void func_ov004_02200720(void)
{
    data_ov004_02293a58.bg = func_0208cc68();
    data_ov004_02293a58.obj = func_0208cc54();
    data_ov004_02293a58.bgExtPltt = func_0208cc30();
    data_ov004_02293a58.objExtPltt = func_0208cc0c();
    data_ov004_02293a58.tex = func_0208cbf8();
    data_ov004_02293a58.texPltt = func_0208cbe4();
    data_ov004_02293a58.clearImage = func_0208cbd0();
    data_ov004_02293a58.subBg = func_0208cb94();
    data_ov004_02293a58.subObj = func_0208cb80();
    data_ov004_02293a58.subBgExtPltt = func_0208cb58();
    data_ov004_02293a58.subObjExtPltt = func_0208cb30();
    data_ov004_02293a58.arm7 = func_0208cbbc();
    data_ov004_02293a58.lcdc = func_0208cba8();
    GX_SetBankForARM7(data_ov004_02293a58.arm7);
    func_ov004_02200558();
}
