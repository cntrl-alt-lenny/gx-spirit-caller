/* func_0209dd80: critsec — disable, query, conditional 3-helper chain, restore. */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern int  func_0209db98(void);
extern int  func_0209da94(int a, int b);
extern void func_0209d694(void);
extern int  func_02096340(int a, int b);

extern int data_021a8c4c;
extern unsigned short data_021a8c48;

int func_0209dd80(void) {
    int saved = OS_DisableIrq();
    if (func_0209db98() != 0) {
        OS_RestoreIrq(saved);
        return 3;
    }
    {
        int r = func_0209da94(1, 0);
        if (r != 0) return r;
    }
    func_0209d694();
    func_02096340(0xa, 0);
    data_021a8c4c = 0;
    data_021a8c48 = 0;
    OS_RestoreIrq(saved);
    return 0;
}
