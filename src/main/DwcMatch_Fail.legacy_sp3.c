extern void func_0204bd8c(void);
extern void func_0204525c(int a0, int a1);
extern int func_02049038(int a0, void *a1, int a2);
extern void *DwcMatch_GetWork(void);
extern int func_02049120(int v);
extern void func_0204f280(void);
extern int data_020ff9c4;

typedef void (*FnPtr)(int, int, int, int, int, int);

void DwcMatch_Fail(int a0, int a1) {
    void *obj;
    int r7, r8;
    void *saved;
    int r5v;

    obj = DwcMatch_GetWork();
    if (obj == 0) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    func_0204bd8c();
    func_0204525c(a0, a1);
    func_02049038(1, &data_020ff9c4, 0);
    obj = DwcMatch_GetWork();
    r7 = (*(unsigned char *)((char *)obj + 0x15) == 2) ? 1 : 0;
    obj = DwcMatch_GetWork();
    r8 = (*(int *)((char *)obj + 0x20c) == 0) ? 1 : 0;
    saved = DwcMatch_GetWork();
    obj = DwcMatch_GetWork();
    r5v = func_02049120(*(int *)((char *)obj + 0x20c));
    obj = DwcMatch_GetWork();
    ((FnPtr)(*(void **)((char *)saved + 0x464)))(a0, 0, r8, r7, r5v, *(int *)((char *)obj + 0x468));
    func_0204f280();
}
