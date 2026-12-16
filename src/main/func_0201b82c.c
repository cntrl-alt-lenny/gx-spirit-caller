typedef unsigned long long u64;
struct Low8 { unsigned int b:8; };
struct Rng { u64 state, mult, add; };
extern struct Rng data_02102c64;
extern signed char data_020b5b80[];
extern char *GetSystemWork(void);
/* This caller uses the int returned in r0 by func_0201969c through the void-labelled thunk. */
extern int func_02018a2c(void *p);
extern unsigned int func_0201b7e0(void *obj);
extern int func_02019210(int);
extern unsigned int func_02019184(int);
extern int SysWork_GetPointDistance(void);
extern int func_02018f80(void);
extern int func_02018f90(void);
extern int func_ov000_021b31c0(int, int, int, int);
extern unsigned int func_020195ec(void);
extern int func_0201942c(int);
extern int func_0201a0e0(int);
extern unsigned int func_02019ea4(int);
extern int func_02019f94(int);
extern int func_02018dcc(int);
extern int func_02019820(void *arg0);
extern int func_020197ac(int);
extern int func_02019898(int);
extern int func_02018d98(int);
extern int func_02019858(int);
extern int func_020198ec(void *arg0);
#define RANDOM() (data_02102c64.state = data_02102c64.mult * data_02102c64.state + data_02102c64.add, (unsigned int)(((u64)(unsigned int)(data_02102c64.state >> 32) * 101) >> 32))
int func_0201b82c(unsigned int *obj) {
    int id = func_02018a2c(GetSystemWork());
    unsigned int mode = func_0201b7e0(obj);
    unsigned int roll;
    int a;
    func_02019210(id);
    switch (mode) {
    case 2:
        func_02019184(0);
        SysWork_GetPointDistance();
        break;
    case 6:
        if (id == 0x2f) { obj[4] |= 0x10; break; }
        a = func_02018f80();
        if (func_ov000_021b31c0(a, func_02018f90(), id, 1)) {
            if (data_020b5b80[id * 7] == 2) obj[4] |= 0x200;
            else obj[4] |= 0x100;
        } else obj[4] |= 0x80;
        break;
    case 7:
        id = ((struct Low8 *)&obj[5])->b;
        if (func_020195ec()) break;
        if (func_0201942c(id)) {
            roll = RANDOM();
            if (roll < func_0201a0e0(id)) obj[4] |= 0x20;
        } else if (func_02019ea4(id)) {
            roll = RANDOM();
            if (roll < func_02019f94(id)) obj[4] |= 2;
        } else if (!func_02018dcc(id) && func_02019820(id)) {
            roll = RANDOM();
            if (roll < func_020197ac(id)) obj[4] |= 4;
        } else if (func_02018dcc(id)) {
            if (func_02019898(id) && !func_02018d98(id)) {
                roll = RANDOM();
                if (roll < func_02019858(id)) obj[4] |= 8;
            } else {
                roll = RANDOM();
                if (roll < func_020198ec(id)) obj[4] |= 0x10;
            }
        }
        break;
    case 8: break;
    }
    return 0;
}
