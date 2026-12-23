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
extern void func_0208d204(int v);
extern void func_ov004_022007b8(void);

void func_ov004_02200980(void)
{
    data_ov004_02293cb8.bg = func_0208cd50();
    data_ov004_02293cb8.obj = func_0208cd3c();
    data_ov004_02293cb8.bgExtPltt = func_0208cd18();
    data_ov004_02293cb8.objExtPltt = func_0208ccf4();
    data_ov004_02293cb8.tex = func_0208cce0();
    data_ov004_02293cb8.texPltt = func_0208cccc();
    data_ov004_02293cb8.clearImage = func_0208ccb8();
    data_ov004_02293cb8.subBg = func_0208cc7c();
    data_ov004_02293cb8.subObj = func_0208cc68();
    data_ov004_02293cb8.subBgExtPltt = func_0208cc40();
    data_ov004_02293cb8.subObjExtPltt = func_0208cc18();
    data_ov004_02293cb8.arm7 = func_0208cca4();
    data_ov004_02293cb8.lcdc = func_0208cc90();
    func_0208d204(data_ov004_02293cb8.arm7);
    func_ov004_022007b8();
}
