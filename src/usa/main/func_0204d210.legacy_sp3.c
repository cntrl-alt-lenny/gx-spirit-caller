/* The thunk forwards r0 and r1, and its caller consumes the returned r0. */
#include "../game/match_record.h"

extern void *GsBrowser_GetServer(void *, int);
extern int GsServer_GetIntField(void *, void *, int);
extern int GsServer_GetAddress(void *p);
extern unsigned short GsServer_GetPort(unsigned short *s);
extern long long OS_GetTick(void);
extern int func_0204ea5c(int, int, int, int, int *, int);
extern char data_020ff8a0[];
#define W(p,o) (*(int *)((char *)(p)+(o)))
int func_0204d210(int a, int b) {
    int args[3];
    int count;
    int mode;
    void *obj;
    MatchRecord *p;
    long long t;
    if (b != 0 || (DwcMatch_GetWork()->unk1c == 0 && DwcMatch_GetWork()->unk1a == 0)) {
        DwcMatch_GetWork()->unk1b4 = 1;
        p = DwcMatch_GetWork();
        t = OS_GetTick();
        W(p,0x1b8) = (int)t;
        W(p,0x1bc) = (int)(t >> 32);
        DwcMatch_GetWork()->unkf4[0] = a;
        return 0;
    }
    if (DwcMatch_GetWork()->mode == 0) {
        obj = GsBrowser_GetServer(*(void **)((char *)DwcMatch_GetWork()+0xe4),0);
        p = DwcMatch_GetWork();
        p->unkf4[0] = GsServer_GetIntField(obj,data_020ff8a0,0);
        p = DwcMatch_GetWork();
        p->unk24[0] = GsServer_GetAddress(obj);
        p = DwcMatch_GetWork();
        p->unka4[0] = GsServer_GetPort(obj);
        p = DwcMatch_GetWork();
        p->unk1fc = DwcMatch_GetWork()->unkf4[0];
        count = 1;
    } else {
        if (DwcMatch_GetWork()->mode == 1) DwcMatch_GetWork()->unkf4[0] = a;
        DwcMatch_GetWork()->unk1fc = a;
        args[1] = DwcMatch_GetWork()->unk1c;
        args[2] = DwcMatch_GetWork()->unk1a;
        count = 3;
    }
    DwcMatch_GetWork()->unk1c0 = 0x1770;
    p = DwcMatch_GetWork();
    t = OS_GetTick();
    W(p,0x1c4) = (int)t;
    W(p,0x1c8) = (int)(t >> 32);
    DwcMatch_GetWork()->unk1b4 = 0;
    mode = DwcMatch_GetWork()->unk200 != 0 ? 11 : 1;
    args[0] = DwcMatch_GetWork()->mode;
    p = DwcMatch_GetWork();
    return func_0204ea5c(mode,a,p->unk24[0],DwcMatch_GetWork()->unka4[0],args,count);
}
