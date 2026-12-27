#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern void *GsBrowser_GetServer(void *, int);
extern int GsServer_GetIntField(void *self, void *name, int fallback);
extern int GsServer_GetAddress(void *p);
extern unsigned short GsServer_GetPort(unsigned short *s);
extern int DwcMatch_SendMatchCommand(int type, int, int, int, int *values, int count);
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
        obj = GsBrowser_GetServer(*(void **)((char *)DwcMatch_GetWork()+0xe4),0);
        p = DwcMatch_GetWork();
        W(p,0xf4) = GsServer_GetIntField(obj,data_020ff980,0);
        p = DwcMatch_GetWork();
        W(p,0x24) = GsServer_GetAddress(obj);
        p = DwcMatch_GetWork();
        H(p,0xa4) = GsServer_GetPort(obj);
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
    return DwcMatch_SendMatchCommand(mode,a,W(p,0x24),H(DwcMatch_GetWork(),0xa4),args,count);
}
