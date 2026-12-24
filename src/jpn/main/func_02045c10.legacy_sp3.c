extern int func_0206249c(void *);
extern int func_02054b88(void);
extern void func_0204520c(int, int);
extern int data_0219da10;
extern int *gDwcControl;

void func_02045c10(void *arg0) {
    func_0206249c(arg0);
    data_0219da10 = func_02054b88();
    func_0204520c(9, 0xfffe8515);
    *gDwcControl = 0;
}
