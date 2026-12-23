#include "../game/match_record.h"

extern int func_020467c0(void);
extern void *func_02046778(int i);
extern void *func_020466f4(int i);
extern void func_0204ffe0(int a0, int a1);
extern void func_020500a4(void);
extern void func_0204c398(int state);
extern int strtoul(char *s, int end, int base);
/* Thunk source signatures omit forwarded arguments and the 62790 return. */
extern void func_02062710(void *p, char *msg, int code);
extern int func_0206271c(void *p, void *src);
typedef struct { char pad[0x40]; int field_40; } Obj020624cc;
extern void func_02062458(Obj020624cc *self, int val);
extern char data_020ff980[], data_020ff98c[], data_020ff998[];
#define BYTE(p,n) (*(unsigned char *)((char *)(p)+(n)))
#define HALF(p,n) (*(unsigned short *)((char *)(p)+(n)))
#define WORD(p,n) (*(int *)((char *)(p)+(n)))
void func_020503dc(int unused, Obj020624cc *obj, int a, int b, int amount, char *text) {
    int slot;
    MatchRecord *base;
    void *other;
    int value;
    void *entry;
    void *ptr;
    if (!func_0204987c() || func_0204987c()->state != 7 || func_0204987c()->unk1a1 != 0) {
        func_02062710(obj,data_020ff980,-1);
        return;
    }
    slot = func_020467c0();
    if (slot == -1) {
        func_02062710(obj,data_020ff98c,-1);
        func_0204ffe0(6,0xfffeabc4);
        return;
    }
    base = func_0204987c();
    if (a != WORD((char *)base + func_0204987c()->count*4,0x208) ||
        (base = func_0204987c(), b != HALF((char *)base + func_0204987c()->count*2,0x288))) {
        if (*(unsigned char *)text != 0 && (value = strtoul(text,0,10), other = func_0204987c(), value == WORD((char *)other + func_0204987c()->count*4,0xf4))) {
                base = func_0204987c();
                WORD((char *)base + func_0204987c()->count*4,0x208) = a;
                base = func_0204987c();
                HALF((char *)base + func_0204987c()->count*2,0x288) = b;
        } else {
            func_02062710(obj,data_020ff998,-1);
            return;
        }
    }
    base = func_0204987c();
    WORD(base,0x184) = 0;
    WORD(base,0x188) = 0;
    if (!func_0206271c(obj,*(void **)((char *)func_0204987c()+8))) {
        func_0204ffe0(6,0xfffec5e6);
        return;
    }
    func_020500a4();
    if (func_0204987c()->count == 0) {
        value = amount >> 1;
        if (value >= 0xffff) value = 0xffff;
        func_0204987c()->unk1a8 = value;
    }
    ptr = func_02046778(slot);
    entry = func_020466f4(slot);
    *(Obj020624cc **)ptr = obj;
    base = func_0204987c();
    base->count++;
    BYTE(entry,0) = slot;
    base = func_0204987c();
    BYTE(entry,1) = BYTE((char *)base + (func_0204987c()->count-1),0x2c8);
    HALF(entry,2) = 0;
    WORD(entry,4) = 0;
    func_02062458(obj,(int)entry);
    func_0204c398(2);
}
