typedef signed int s32;
typedef struct { int x; unsigned mode:3; unsigned rest:29; } Settings;
typedef struct { int a, b, c; unsigned active:1; unsigned rest:31; } Entry;
typedef struct { int mode, a, b, c; Entry entries[2]; } State;

extern Settings data_02104f4c;
extern char data_ov006_0224f2ac[], data_ov006_021cf1b0[], data_ov006_0224f448[];
extern int data_ov006_0224f290[];
extern State data_ov006_0225cb88;
/* data_ov006_0225cb88.entries: symbols.txt names it on its own, and only two names match. */
extern Entry data_ov006_0225cb98[];

extern int func_0202adf8(int a0);
extern void func_0202ae1c(s32 arg0);
extern void func_0202c070(int unused0);
extern void func_020018d4(int mask);
extern void func_0200197c(int flags, int offset, int arg2);
extern void func_02001d68(int arg);
extern int func_ov006_021b5dec(char *base);
extern int func_ov006_021b60a4(char *p, int mode, int slot);
extern int func_ov006_021b6bac(char *base, int sel);
extern int func_020373cc(int a, int b, int c, int d);

static inline void init_state(void) {
    long i;
    data_ov006_0225cb88.mode = 4;
    data_ov006_0225cb88.a = 0;
    data_ov006_0225cb88.b = 0;
    data_ov006_0225cb88.c = 0;
    for (i = 0; i < 2; i++) {
        data_ov006_0225cb88.entries[i].a = 0;
        data_ov006_0225cb88.entries[i].b = 0;
        if ((i ? 1 : 0) != 0)
            data_ov006_0225cb88.entries[i].c = func_ov006_021b6bac(data_ov006_0224f448, 1);
        else
            data_ov006_0225cb88.entries[i].c = 50;
        data_ov006_0225cb98[i].active = (data_ov006_0225cb88.entries[i].c > 6) ? 1 : 0;
    }
}

int func_ov006_021b40ac(void) {
    func_0202adf8((int)data_ov006_0224f2ac);
    func_0202ae1c(data_02104f4c.mode);
    func_0202c070(data_02104f4c.mode);
    func_020018d4(0xa0);
    func_0200197c(4, (int)data_ov006_021cf1b0, 0x80000);
    func_02001d68(data_02104f4c.mode);
    func_ov006_021b5dec(data_ov006_0224f448);
    if (data_ov006_0224f290[4] == 2)
        func_ov006_021b60a4(data_ov006_0224f448, 3, 0);
    if (data_ov006_0224f290[4] == 1) {
        init_state();
        data_ov006_0225cb88.mode = 5;
    } else if (data_ov006_0224f290[4] == 2) {
        init_state();
        data_ov006_0225cb88.mode = 6;
    } else {
        init_state();
    }
    func_020373cc(0x24, 1, 0, -1);
    data_ov006_0224f290[3] = 1;
    data_ov006_0224f290[0] = 2;
    return 1;
}
