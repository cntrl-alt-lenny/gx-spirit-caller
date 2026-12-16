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
extern Global data_ov000_021c73e4;
extern State data_ov011_021d403c;
extern Config data_ov011_021d4000;
extern void func_ov011_021d1d30(void);
extern void func_ov011_021cbc1c(void);
extern void data_ov006_021cbf28(void);
extern void data_ov012_021cc344(void);
extern void func_ov011_021cf0c8(void);
extern void func_ov011_021d12c0(void);
extern void func_ov011_021d1884(void);
extern void func_ov011_021cf228(void);
extern void func_ov011_021ce50c(void);
extern int func_ov011_021cffe4(void);
extern int func_ov011_021d02a4(void);
extern void func_ov011_021cf640(void);
extern void func_ov011_021ccb6c(void);
extern void func_ov011_021ca538(int value);
extern void func_ov000_021b1ab4(void);
extern void func_ov011_021cc8bc(void);
extern void func_ov011_021cc814(void);
extern void func_02005e20(int which);
extern void func_02005ca0(int which);
extern void func_ov000_021ab8f8(void);
int func_ov011_021d07b0(void) {
    State *s = &data_ov011_021d403c;
    int result = 0;
    data_ov000_021c73e4.flags |= 0x40;
    func_ov011_021d1d30();
    if (data_ov011_021d4000.mode == 1) {
        func_ov011_021cbc1c();
        data_ov006_021cbf28();
    }
    data_ov012_021cc344();
    func_ov011_021cf0c8();
    func_ov011_021d12c0();
    func_ov011_021d1884();
    func_ov011_021cf228();
    func_ov011_021ce50c();
    switch (s->mode) {
    case 0: result = func_ov011_021cffe4(); break;
    case 1: result = func_ov011_021d02a4(); break;
    }
    func_ov011_021cf640();
    func_ov011_021ccb6c();
    func_ov011_021ca538(s->value);
    func_ov000_021b1ab4();
    func_ov011_021cc8bc();
    func_ov011_021cc814();
    func_02005e20(1);
    func_02005e20(2);
    func_02005ca0(1);
    func_02005ca0(2);
    func_ov000_021ab8f8();
    return result;
}
