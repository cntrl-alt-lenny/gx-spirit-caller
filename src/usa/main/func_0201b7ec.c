typedef unsigned long long u64;
struct Low8 { unsigned int b:8; };
struct Rng { u64 state, mult, add; };
extern struct Rng data_02102b84;
extern signed char data_020b5a8c[];
extern char *GetSystemWork(void);
/* This caller uses the int returned in r0 by func_02019668 through the void-labelled thunk. */
extern int func_020189f8(void *p);
extern unsigned int func_0201b7a0(void *obj);
extern int func_020191dc(int);
extern unsigned int func_02019150(int);
extern int SysWork_GetPointDistance(void);
extern int func_02018f4c(void);
extern int func_02018f5c(void);
extern int func_ov000_021b30d4(int, int, int, int);
extern unsigned int func_020195b8(void);
extern int func_020193f8(int);
extern int func_0201a0ac(int);
extern unsigned int func_02019e70(int);
extern int func_02019f60(int);
extern int func_02018d98(int);
extern int func_020197ec(void *arg0);
extern int func_02019778(int);
extern int func_02019864(int);
extern int func_02018d64(int);
extern int func_02019824(int);
extern int func_020198b8(void *arg0);
#define RANDOM() (data_02102b84.state = data_02102b84.mult * data_02102b84.state + data_02102b84.add, (unsigned int)(((u64)(unsigned int)(data_02102b84.state >> 32) * 101) >> 32))
int func_0201b7ec(unsigned int *obj) {
    int id = func_020189f8(GetSystemWork());
    unsigned int mode = func_0201b7a0(obj);
    unsigned int roll;
    int a;
    func_020191dc(id);
    switch (mode) {
    case 2:
        func_02019150(0);
        SysWork_GetPointDistance();
        break;
    case 6:
        if (id == 0x2f) { obj[4] |= 0x10; break; }
        a = func_02018f4c();
        if (func_ov000_021b30d4(a, func_02018f5c(), id, 1)) {
            if (data_020b5a8c[id * 7] == 2) obj[4] |= 0x200;
            else obj[4] |= 0x100;
        } else obj[4] |= 0x80;
        break;
    case 7:
        id = ((struct Low8 *)&obj[5])->b;
        if (func_020195b8()) break;
        if (func_020193f8(id)) {
            roll = RANDOM();
            if (roll < func_0201a0ac(id)) obj[4] |= 0x20;
        } else if (func_02019e70(id)) {
            roll = RANDOM();
            if (roll < func_02019f60(id)) obj[4] |= 2;
        } else if (!func_02018d98(id) && func_020197ec(id)) {
            roll = RANDOM();
            if (roll < func_02019778(id)) obj[4] |= 4;
        } else if (func_02018d98(id)) {
            if (func_02019864(id) && !func_02018d64(id)) {
                roll = RANDOM();
                if (roll < func_02019824(id)) obj[4] |= 8;
            } else {
                roll = RANDOM();
                if (roll < func_020198b8(id)) obj[4] |= 0x10;
            }
        }
        break;
    case 8: break;
    }
    return 0;
}
