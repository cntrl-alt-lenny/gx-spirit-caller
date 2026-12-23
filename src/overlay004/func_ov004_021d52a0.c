extern void *func_0203268c(void);
/* definition is void, but this caller stores the r0 left by the call */
extern int func_020337b8(void *o, int a);
extern int func_0202c0c0(int id);
extern void func_ov004_021d8798(void *p, int a, int b);
extern int func_ov004_021d3f44(char *p);
extern int data_ov004_022915e8;

void func_ov004_021d52a0(char *p) {
    int flag;
    if (*(int *)(p + 0x38) != 0) {
        *(int *)(p + 0x38) = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(&data_ov004_022915e8, func_0202c0c0(0x66d), 3);
        *(int *)(p + 0x258) = 0;
    }
    if (*(int *)(p + 0x258) == 0) {
        *(int *)(p + 0x258) = func_020337b8(func_0203268c(), *(signed char *)(p + 0x260));
    }
    func_ov004_021d3f44(p);
}
