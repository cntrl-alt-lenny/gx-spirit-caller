typedef unsigned int u32;
typedef struct {
    char pad0[0x268];
    u32 lo268:5;
    u32 value268:4;
    u32 hi268:23;
    u32 unused26c;
    u32 flags270;
    u32 lo274:9;
    u32 mode274:4;
    u32 value274:8;
    u32 hi274:11;
    u32 unused278, unused27c;
    u32 flags280;
    signed int state:8;
    u32 value284:4;
    u32 idx284:8;
    u32 end284:8;
    u32 hi284:4;
} State;
extern State data_ov011_021d3f5c;
extern unsigned func_ov011_021ca5cc(void);
extern void func_ov011_021cb154(void);
extern int func_ov011_021cc734(void);
extern void func_ov011_021cce78(void);
extern void func_ov011_021ccf08(void);
extern void func_ov011_021cdad0(void);
extern void func_ov011_021ce280(void);
extern void func_ov011_021cef38(void);
extern void func_ov011_021cef84(void);
extern int func_ov011_021cef9c(void);
extern int func_ov011_021d1a58(void);
extern void func_ov011_021d1a80(int idx);
void func_ov011_021d1c40(void) {
    State *s = &data_ov011_021d3f5c;
    switch (s->state) {
    case 1:
        if (func_ov011_021ca5cc() == 0) s->state = 0;
        break;
    case 2:
        if (func_ov011_021cef9c() != 0) s->state = 0;
        break;
    case 3:
        if ((s->mode274 == 0 && s->value274 == 20) ||
            (s->mode274 == 1 && s->value274 == 0)) {
            func_ov011_021cef84();
            s->value268 = s->value284;
            s->state = 4;
        }
        break;
    case 4:
        if (func_ov011_021ca5cc() == 0) {
            s->flags280 |= 0x200;
            func_ov011_021cb154();
            func_ov011_021cef38();
            s->state = 5;
        }
        break;
    case 5:
        if (func_ov011_021cef9c() != 0) {
            func_ov011_021cef84();
            func_ov011_021cc734();
            func_ov011_021cdad0();
            func_ov011_021ce280();
            func_ov011_021ccf08();
            s->state = 6;
        }
        break;
    case 6:
        if ((s->mode274 == 0 && s->value274 == 20) ||
            (s->mode274 == 1 && s->value274 == 0)) {
            func_ov011_021d1a80(s->idx284);
            s->state = 7;
        }
        break;
    case 7:
        if (func_ov011_021d1a58() == 0) {
            func_ov011_021cce78();
            s->flags270 &= ~0x10000000;
            s->state = 0;
            s->end284 = 0;
        }
        break;
    }
}
