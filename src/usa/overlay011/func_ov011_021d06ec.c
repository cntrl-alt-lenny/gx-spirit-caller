typedef struct {
    char pad[0x140];
    unsigned int flags;
} Global;
typedef struct {
    char pad[0x274];
    unsigned int unused : 9;
    unsigned int mode : 4;
    unsigned int rest : 19;
    char pad2[0x10];
    int value;
} State;
typedef struct {
    char pad[0x2a0];
    int mode;
} Config;
extern Global data_ov000_021c7304;
extern State data_ov011_021d3f5c;
extern Config data_ov011_021d3f20;
extern void func_ov011_021d1c40(void);
extern void func_ov011_021cbb58(void);
extern void func_ov011_021cbe64(void);
extern void func_ov011_021cc280(void);
extern void func_ov011_021cf004(void);
extern void func_ov011_021d11fc(void);
extern void func_ov011_021d17c0(void);
extern void func_ov011_021cf164(void);
extern void func_ov011_021ce448(void);
extern int func_ov011_021cff20(void);
extern int func_ov011_021d01e0(void);
extern void func_ov011_021cf57c(void);
extern void func_ov011_021ccaa8(void);
extern void func_ov011_021ca458(int value);
extern void func_ov000_021b19c8(void);
extern void func_ov011_021cc7f8(void);
extern void func_ov011_021cc750(void);
extern void func_02005e04(int which);
extern void func_02005c84(int which);
extern void func_ov000_021ab818(void);
int func_ov011_021d06ec(void) {
    State *s = &data_ov011_021d3f5c;
    int result = 0;
    data_ov000_021c7304.flags |= 0x40;
    func_ov011_021d1c40();
    if (data_ov011_021d3f20.mode == 1) {
        func_ov011_021cbb58();
        func_ov011_021cbe64();
    }
    func_ov011_021cc280();
    func_ov011_021cf004();
    func_ov011_021d11fc();
    func_ov011_021d17c0();
    func_ov011_021cf164();
    func_ov011_021ce448();
    switch (s->mode) {
    case 0: result = func_ov011_021cff20(); break;
    case 1: result = func_ov011_021d01e0(); break;
    }
    func_ov011_021cf57c();
    func_ov011_021ccaa8();
    func_ov011_021ca458(s->value);
    func_ov000_021b19c8();
    func_ov011_021cc7f8();
    func_ov011_021cc750();
    func_02005e04(1);
    func_02005e04(2);
    func_02005c84(1);
    func_02005c84(2);
    func_ov000_021ab818();
    return result;
}
