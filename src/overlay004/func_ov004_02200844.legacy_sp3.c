/* func_ov004_02200844: put back the VRAM bank assignment that
 * func_ov004_02200980 saved, then clear blending and BG scroll on both
 * screens and call func_0209aa64(1). */

typedef unsigned short u16;
typedef unsigned int u32;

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
extern void func_ov004_022007b8(void);

/* The bank setters are defined with a u16 parameter, but this caller passes
 * the whole saved word without narrowing it, so they are declared with int
 * here, as in func_0208f1c4 and func_0208f38c. */
extern void func_0208da2c(int v);
extern void func_0208d8c0(int v);
extern void func_0208d7ac(int v);
extern void func_0208d6f4(int v);
extern void func_0208d4f0(int v);
extern void func_0208d3fc(int v);
extern void func_0208d2bc(int v);
extern void func_0208d138(int v);
extern void func_0208d0bc(int v);
extern void func_0208d030(int v);
extern void func_0208cfa4(int v);
extern void func_0208d1e4(int a0);
extern int func_0209aa64(int arg0);

void func_ov004_02200844(void)
{
    func_0208cd50();
    func_0208cd3c();
    func_0208cc7c();
    func_0208cc68();
    func_ov004_022007b8();

    func_0208da2c(data_ov004_02293cb8.bg);
    func_0208d8c0(data_ov004_02293cb8.obj);
    func_0208d7ac(data_ov004_02293cb8.bgExtPltt);
    func_0208d6f4(data_ov004_02293cb8.objExtPltt);
    func_0208d4f0(data_ov004_02293cb8.tex);
    func_0208d3fc(data_ov004_02293cb8.texPltt);
    func_0208d2bc(data_ov004_02293cb8.clearImage);
    func_0208d138(data_ov004_02293cb8.subBg);
    func_0208d0bc(data_ov004_02293cb8.subObj);
    func_0208d030(data_ov004_02293cb8.subBgExtPltt);
    func_0208cfa4(data_ov004_02293cb8.subObjExtPltt);
    func_0208d1e4(data_ov004_02293cb8.lcdc);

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

    func_0209aa64(1);
}
