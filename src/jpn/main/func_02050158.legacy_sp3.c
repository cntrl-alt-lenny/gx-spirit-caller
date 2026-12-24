#include "../game/match_record.h"

extern int func_020467c0(void);
extern void *func_02046778(int i);
extern void *func_020466f4(int i);
extern int func_0204a848(int code);
extern int func_0204cbac(int a0);
extern void DwcMatch_Fail(int a0, int a1);
extern void func_0204c398(int state);
typedef struct { char pad[0x40]; int field_40; } Obj020624cc;
extern void func_02062458(Obj020624cc *self, int val);
extern char *func_02064f10(unsigned int addr, int port, char *buf);
extern int func_0206258c(void *obj, void *out, char *addr, char *text, int a, int timeout, void *arg, int flag);
extern int OS_SNPrintf(char *buf, unsigned int len, const char *fmt, ...);
extern char data_020ff888[];
typedef struct { char pad[0x14]; volatile unsigned char index; char pad2[0x1fb]; unsigned int ips[32]; unsigned short ports[32]; } Context;
#define B(p,n) (*(unsigned char *)((char *)(p)+(n)))
#define H(p,n) (*(unsigned short *)((char *)(p)+(n)))
#define W(p,n) (*(int *)((char *)(p)+(n)))
#define P(p,n) (*(void **)((char *)(p)+(n)))
void func_02050158(Obj020624cc *obj, int action) {
    char buf[12];
    MatchRecord *base;
    void *a;
    void *b;
    void *c;
    char *addr;
    int result;
    int slot;
    void *entry;
    void *ptr;
    void *d;
    unsigned int ip;
    int port;
    int ix, iy;
    if (!DwcMatch_GetWork()) return;
    if (DwcMatch_GetWork()->state != 7 && DwcMatch_GetWork()->state != 12) return;
    if (action != 0) {
        if (action == 5) {
        return;
    } else if (action == 6) {
        base = DwcMatch_GetWork();
        base->unkc++;
        if (DwcMatch_GetWork()->unkc > 5) {
            DwcMatch_GetWork()->unkc = 0;
            base = DwcMatch_GetWork();
            func_0204cbac(W((char *)base + DwcMatch_GetWork()->unk14*4,0xf4));
            return;
        }
        OS_SNPrintf(buf,12,data_020ff888,DwcMatch_GetWork()->unk1f8);
        base = DwcMatch_GetWork();
        a = DwcMatch_GetWork();
        b = DwcMatch_GetWork();
        c = DwcMatch_GetWork();
        d = DwcMatch_GetWork();
        addr = func_02064f10(W((char *)a + ((Context *)b)->index*4,0x208),H((char *)c + ((Context *)d)->index*2,0x288),0);
        result = func_0206258c(*(void **)base->unk4,0,addr,buf,-1,5000,P(DwcMatch_GetWork(),8),0);
        if (result == 1) {
            func_0204a848(result);
            return;
        }
        if (result == 0) return;
        base = DwcMatch_GetWork();
        if (func_0204cbac(W((char *)base + DwcMatch_GetWork()->unk14*4,0xf4)) == 0) return;
    } else {
        base = DwcMatch_GetWork();
        if (func_0204cbac(W((char *)base + (DwcMatch_GetWork()->count+1)*4,0xf4)) == 0) return;
    }    } else {
        slot = func_020467c0();
        if (slot == -1) {
            DwcMatch_Fail(6,0xfffeabc4);
            return;
        }
        ptr = func_02046778(slot);
        entry = func_020466f4(slot);
        *(Obj020624cc **)ptr = obj;
        base = DwcMatch_GetWork();
        base->count++;
        B(entry,0) = slot;
        H(entry,2) = 0;
        W(entry,4) = 0;
        base = DwcMatch_GetWork();
        B(entry,1) = B((char *)base + DwcMatch_GetWork()->count,0x2c8);
        func_02062458(obj,(int)entry);
        if (DwcMatch_GetWork()->state == 12) {
            func_0204c398(0);
            return;
        }
        func_0204c398(1);
    }
}
