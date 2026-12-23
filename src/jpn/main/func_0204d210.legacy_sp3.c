/* The thunk forwards r0 and r1, and its caller consumes the returned r0. */
#include "../game/match_record.h"

extern void *func_02068c54(void *, int);
extern int func_020689ac(void *, void *, int);
extern int func_02068968(void *p);
extern unsigned short func_02068944(unsigned short *s);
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
    if (b != 0 || (func_0204987c()->unk1c == 0 && func_0204987c()->unk1a == 0)) {
        func_0204987c()->unk1b4 = 1;
        p = func_0204987c();
        t = OS_GetTick();
        W(p,0x1b8) = (int)t;
        W(p,0x1bc) = (int)(t >> 32);
        func_0204987c()->unkf4[0] = a;
        return 0;
    }
    if (func_0204987c()->mode == 0) {
        obj = func_02068c54(*(void **)((char *)func_0204987c()+0xe4),0);
        p = func_0204987c();
        p->unkf4[0] = func_020689ac(obj,data_020ff8a0,0);
        p = func_0204987c();
        p->unk24[0] = func_02068968(obj);
        p = func_0204987c();
        p->unka4[0] = func_02068944(obj);
        p = func_0204987c();
        p->unk1fc = func_0204987c()->unkf4[0];
        count = 1;
    } else {
        if (func_0204987c()->mode == 1) func_0204987c()->unkf4[0] = a;
        func_0204987c()->unk1fc = a;
        args[1] = func_0204987c()->unk1c;
        args[2] = func_0204987c()->unk1a;
        count = 3;
    }
    func_0204987c()->unk1c0 = 0x1770;
    p = func_0204987c();
    t = OS_GetTick();
    W(p,0x1c4) = (int)t;
    W(p,0x1c8) = (int)(t >> 32);
    func_0204987c()->unk1b4 = 0;
    mode = func_0204987c()->unk200 != 0 ? 11 : 1;
    args[0] = func_0204987c()->mode;
    p = func_0204987c();
    return func_0204ea5c(mode,a,p->unk24[0],func_0204987c()->unka4[0],args,count);
}
