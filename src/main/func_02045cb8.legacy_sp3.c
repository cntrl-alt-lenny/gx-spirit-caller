extern int func_02062510(void *);
extern int func_02054bfc(void);
extern void func_0204525c(int, int);
extern int data_0219daf0;
extern int *gDwcControl;

void func_02045cb8(void *arg0) {
    func_02062510(arg0);
    data_0219daf0 = func_02054bfc();
    func_0204525c(9, 0xfffe8515);
    *gDwcControl = 0;
}
