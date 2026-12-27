extern char *DwcMatch_GetWork(void);
extern int func_02062510(int);
extern int func_02062528(int);
extern int GsReport_InitReporting(void *, int, int, int, int, int, int, void *, void *, void *, void *, void *, void *, int);
extern int func_0204aa0c(int code);
extern void func_0206763c(int, void *);
extern void func_0206766c(int, void *);
extern void func_02067654(int, void *);
extern void GsReport_ReportStateChange(int);
extern void func_02049d70(unsigned char *src, unsigned int size);
extern void func_02049e84(unsigned int value);
extern void func_02049f38(int arg0, unsigned short arg1);
extern void func_02049f60(void *p);
extern int func_02049f6c(void);
extern void func_02049f74(int arg0, void *arg1);
extern void func_0204a01c(void);
extern void func_0204a020(void);
extern void func_0204a024(int code, int out);

#define W(o) (*(int *)(DwcMatch_GetWork() + (o)))

int func_02051618(int arg) {
    int i;
    int ret;
    if (W(0x10) != 0) {
        return 0;
    }
    W(0x200) = arg;
    for (i = 0; i < 5; i++) {
        char *a = DwcMatch_GetWork();
        int x = func_02062510(*(int *)W(4));
        int y = func_02062528(*(int *)W(4));
        char *b = DwcMatch_GetWork();
        ret = GsReport_InitReporting(a + 0x10, x, y, *(int *)(b + 0x2f4), *(int *)(DwcMatch_GetWork() + 0x2f8), 1, 1,
                            func_0204a024, func_0204a020, func_0204a01c, func_02049f74, func_02049f6c, func_02049f60, 0);
        (void)0;
        if (ret == 0) break;
        if (ret != 3 || i == 4) {
            func_0204aa0c(ret);
            return ret;
        }
    }
    *(int *)(DwcMatch_GetWork() + 0x1c) = 0;
    *(short *)(DwcMatch_GetWork() + 0x1a) = 0;
    func_0206763c(W(0x10), func_02049f38);
    func_0206766c(W(0x10), func_02049e84);
    func_02067654(W(0x10), func_02049d70);
    GsReport_ReportStateChange(W(0x10));
    return ret;
}
