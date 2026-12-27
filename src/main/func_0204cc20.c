#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern int func_0204b850(int a0, int a1);
extern int func_0204bdc4(int a0);
extern void func_0204bf00(void);
extern void func_0204bf44(int action);
extern int func_0204cf7c(int a, int b, int c);
extern void GsNat_CancelNegotiation(int unused0);
typedef struct Mgr Mgr;
extern void GsReport_ReportStateChange(Mgr *m);
#define B(o) (*(unsigned char *)((char *)DwcMatch_GetWork() + (o)))
#define W(o) (*(int *)((char *)DwcMatch_GetWork() + (o)))
typedef struct { char pad[0xf4]; int entries[32]; } EntryCtx;
int func_0204cc20(int a0) {
    int flag;
    char *p;
    int i;
    if (B(0x17) != 0 && W(0x20) == W(0x200)) {
        flag = 0;
    } else {
        flag = 1;
    }
    if (flag != 0) {
        B(0x17) = 0;
        W(0x20) = 0;
        GsReport_ReportStateChange(*(Mgr **)((char *)DwcMatch_GetWork() + 0x10));
    }
    if (B(0xd) < 31) {
        p = DwcMatch_GetWork();
        *(int *)(p + (B(0xd) + 1) * 4 + 0xf4) = 0;
    }
    B(0x3cc) = 0xff;
    if (W(0x19c) != 0) {
        GsNat_CancelNegotiation(W(0x19c));
        W(0x19c) = 0;
    }
    p = DwcMatch_GetWork();
    *(unsigned char *)(p + 0x14) = B(0xd);
    W(0x204) = 0;
    if (flag == 0) {
        if (B(0x15) != 3) func_0204bf00();
    } else if (B(0x15) == 0) {
        long long time;
        DwcMatch_SetState(3);
        W(0xe8) = 2;
        p = DwcMatch_GetWork();
        time = OS_GetTick();
        *(int *)(p + 0xec) = (int)time;
        *(int *)(p + 0xf0) = (int)(time >> 32);
    } else if (B(0x15) == 1) {
        DwcMatch_SetState(4);
        func_0204cf7c(1, 0, 0);
    } else if (B(0x15) == 2) {
        DwcMatch_SetState(14);
        W(0x1d8) = 0;
        *(unsigned short *)((char *)DwcMatch_GetWork() + 0x1b2) = 0;
        func_0204bdc4(a0);
        for (i = 1; i <= B(0xd); i++) {
            if (func_0204b850(((EntryCtx *)DwcMatch_GetWork())->entries[i], 13) == 0) return 0;
        }
        if (B(0xd) == 0) func_0204bf44(2);
    }
    return 1;
}

