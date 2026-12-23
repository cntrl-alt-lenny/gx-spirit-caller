typedef struct { unsigned short count; } state_0201ef3c_t;
typedef struct {
    state_0201ef3c_t *state;
    int pad4;
    void *task;
    void *tasks[2];
} Entry;
typedef struct { int pad0; Entry entries[4]; } State;
extern int func_ov014_021b3ec4(State *p);
extern int func_ov014_021b270c(void *p);
extern void func_02001b84(void);
extern int func_02005c44(int kind);
extern void func_020068fc(void);
extern void func_0202aeec(void);
extern void func_0202c158(void);
extern int func_ov005_021acf28(int a, int b);
extern char data_ov014_021b4f40[];
extern char data_ov014_02234f94[];
extern State data_ov014_02234ff4;
extern char data_ov014_021b4f88[];

int func_ov014_021b2544(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x1f00;
    *(volatile unsigned int *)0x04001000 &= ~0x1f00;
    if (*(int *)(data_ov014_021b4f40 + 0x44) == 0) {
        func_ov014_021b270c(data_ov014_02234f94);
        func_ov014_021b3ec4(&data_ov014_02234ff4);
    }
    func_02005c44(2);
    func_02005c44(1);
    func_02001b84();
    if (*(int *)(data_ov014_02234f94 + 0x2c) != 0) {
        func_ov005_021acf28((int)data_ov014_021b4f88, 0x80000);
        *(int *)data_ov014_021b4f40 = 3;
    } else {
        func_0202c158();
        func_0202aeec();
        func_020068fc();
    }
    return 1;
}
