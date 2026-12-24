#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern void *func_02068cc8(void *, int);
extern int func_02068a20(void *, void *, int);
extern int func_020689dc(void *p);
extern unsigned short func_020689b8(unsigned short *s);
extern int func_0204ead0(int, int, int, int, int *, int);
extern char data_020ff980[];
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define H(p,o) (*(unsigned short *)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
int func_0204d284(int a, int b) {
    int args[3];
    int count;
    int mode;
    void *obj;
    void *p;
    long long t;
    if (b != 0 || (W(DwcMatch_GetWork(),0x1c) == 0 && H(DwcMatch_GetWork(),0x1a) == 0)) {
        W(DwcMatch_GetWork(),0x1bc) = 1;
        p = DwcMatch_GetWork();
        t = OS_GetTick();
        W(p,0x1c0) = (int)t;
        W(p,0x1c4) = (int)(t >> 32);
        W(DwcMatch_GetWork(),0xf4) = a;
        return 0;
    }
    if (B(DwcMatch_GetWork(),0x15) == 0) {
        obj = func_02068cc8(*(void **)((char *)DwcMatch_GetWork()+0xe4),0);
        p = DwcMatch_GetWork();
        W(p,0xf4) = func_02068a20(obj,data_020ff980,0);
        p = DwcMatch_GetWork();
        W(p,0x24) = func_020689dc(obj);
        p = DwcMatch_GetWork();
        H(p,0xa4) = func_020689b8(obj);
        p = DwcMatch_GetWork();
        W(p,0x204) = W(DwcMatch_GetWork(),0xf4);
        count = 1;
    } else {
        if (B(DwcMatch_GetWork(),0x15) == 1) W(DwcMatch_GetWork(),0xf4) = a;
        W(DwcMatch_GetWork(),0x204) = a;
        args[1] = W(DwcMatch_GetWork(),0x1c);
        args[2] = H(DwcMatch_GetWork(),0x1a);
        count = 3;
    }
    W(DwcMatch_GetWork(),0x1c8) = 0x1770;
    p = DwcMatch_GetWork();
    t = OS_GetTick();
    W(p,0x1cc) = (int)t;
    W(p,0x1d0) = (int)(t >> 32);
    W(DwcMatch_GetWork(),0x1bc) = 0;
    mode = W(DwcMatch_GetWork(),0x208) != 0 ? 11 : 1;
    args[0] = B(DwcMatch_GetWork(),0x15);
    p = DwcMatch_GetWork();
    return func_0204ead0(mode,a,W(p,0x24),H(DwcMatch_GetWork(),0xa4),args,count);
}
