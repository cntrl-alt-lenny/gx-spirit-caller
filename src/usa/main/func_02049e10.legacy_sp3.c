#include "../game/match_record.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    u8 pad0[0x174];
    u8 repeats;
    u8 pad175[3];
    u32 value;
    int field17c;
    int field180;
    u8 pad184[0x14];
    int state;
    u8 pad19c[0x228];
    u8 flag;
} State;
extern void func_02049868(int state);
extern int func_0204ecdc(int mode, unsigned int value, void *item);
extern int func_0204a93c(int code);

void func_02049e10(u32 value) {
    State *s;
    if (func_0204987c()->state == 1) {
        func_02049868(6);
    } else if (func_0204987c()->state != 6 &&
               func_0204987c()->state != 11) {
        return;
    }
    if (value == ((State *)func_0204987c())->value) {
        func_0204987c()->unk174++;
    } else {
        func_0204987c()->unk174 = 0;
        ((State *)func_0204987c())->value = value;
    }
    s = (State *)func_0204987c();
    s->field17c = 0;
    s->field180 = 0;
    if (func_0204a93c(func_0204ecdc(1, value, 0)) == 0) {
        func_0204987c()->unk3c4 = 0xff;
    }
}
