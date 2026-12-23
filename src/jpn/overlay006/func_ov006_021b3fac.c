typedef signed int s32;
typedef struct { int x; unsigned mode:3; unsigned rest:29; } Settings;
typedef struct { int a, b, c; unsigned active:1; unsigned rest:31; } Entry;
typedef struct { int mode, a, b, c; Entry entries[2]; } State;

extern Settings data_02104e6c;
extern char data_ov006_0224f18c[], data_ov006_021cf090[], data_ov006_0224f328[];
extern int data_ov006_0224f170[];
extern State data_ov006_0225ca68;
/* data_ov006_0225ca68.entries: symbols.txt names it on its own, and only two names match. */
extern Entry data_ov006_0225ca78[];

extern int func_0202ada4(int a0);
extern void func_0202adc8(s32 arg0);
extern void func_0202c01c(int unused0);
extern void func_020018b4(int mask);
extern void func_0200195c(int flags, int offset, int arg2);
extern void func_02001d48(int arg);
extern int func_ov006_021b5cec(char *base);
extern int func_ov006_021b5fa4(char *p, int mode, int slot);
extern int func_ov006_021b6aac(char *base, int sel);
extern int func_0203737c(int a, int b, int c, int d);

static inline void init_state(void) {
    long i;
    data_ov006_0225ca68.mode = 4;
    data_ov006_0225ca68.a = 0;
    data_ov006_0225ca68.b = 0;
    data_ov006_0225ca68.c = 0;
    for (i = 0; i < 2; i++) {
        data_ov006_0225ca68.entries[i].a = 0;
        data_ov006_0225ca68.entries[i].b = 0;
        if ((i ? 1 : 0) != 0)
            data_ov006_0225ca68.entries[i].c = func_ov006_021b6aac(data_ov006_0224f328, 1);
        else
            data_ov006_0225ca68.entries[i].c = 50;
        data_ov006_0225ca78[i].active = (data_ov006_0225ca68.entries[i].c > 6) ? 1 : 0;
    }
}

int func_ov006_021b3fac(void) {
    func_0202ada4((int)data_ov006_0224f18c);
    func_0202adc8(data_02104e6c.mode);
    func_0202c01c(data_02104e6c.mode);
    func_020018b4(0xa0);
    func_0200195c(4, (int)data_ov006_021cf090, 0x80000);
    func_02001d48(data_02104e6c.mode);
    func_ov006_021b5cec(data_ov006_0224f328);
    if (data_ov006_0224f170[4] == 2)
        func_ov006_021b5fa4(data_ov006_0224f328, 3, 0);
    if (data_ov006_0224f170[4] == 1) {
        init_state();
        data_ov006_0225ca68.mode = 5;
    } else if (data_ov006_0224f170[4] == 2) {
        init_state();
        data_ov006_0225ca68.mode = 6;
    } else {
        init_state();
    }
    func_0203737c(0x24, 1, 0, -1);
    data_ov006_0224f170[3] = 1;
    data_ov006_0224f170[0] = 2;
    return 1;
}
