extern void *DwcMatch_GetWork(void);
extern void func_02068f54(int x);
extern void func_02065e40(void);
extern void DwcMatch_SetState(int x);
extern void func_0204548c(int a, int b, int c);
extern void func_0204b370(void);
extern int data_0219dc90;

void func_0204f280(void) {
    int tmp;

    if (DwcMatch_GetWork() == 0) {
        return;
    }

    if (*(int *)((char *)DwcMatch_GetWork() + 0xe4) != 0) {
        func_02068f54(*(int *)((char *)DwcMatch_GetWork() + 0xe4));
        *(int *)((char *)DwcMatch_GetWork() + 0xe4) = 0;
    }

    func_02065e40();
    DwcMatch_SetState(0);

    tmp = data_0219dc90;
    if (tmp != 0) {
        func_0204548c(4, tmp, 0);
        data_0219dc90 = 0;
    }

    func_0204b370();
    *(unsigned char *)((char *)DwcMatch_GetWork() + 0x18) = 1;
}
