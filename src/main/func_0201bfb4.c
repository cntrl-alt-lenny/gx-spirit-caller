typedef unsigned long long u64;
typedef struct { u64 state; u64 multiplier; u64 increment; } RandomState;
typedef struct {
    int result;
    char pad[0x14];
    unsigned int value : 16;
    unsigned int flags : 16;
} Object;
typedef struct { unsigned int id : 8; unsigned int rest : 24; } Id;
extern RandomState data_02102c64;
extern char data_02104f4c[];
extern char *GetSystemWork(void);
/* This caller uses the ID returned through the thunk from func_0201969c. */
extern int func_02018a2c(void *p);
extern void *func_02018bc0(int x);
extern int func_02018cdc(int p0);
extern void func_02018e40(int a0, int v);
extern int func_02018f80(void);
extern int func_02018f90(void);
extern int func_0201942c(int id);
extern void func_0201967c(int value);
extern int func_0201a170(int a);
extern void func_0201a3a0(void);
/* The caller stores the result left in r0 by the final overlay call. */
extern int func_0201bf80(int a, int b);
extern void func_0201c224(Object *obj, int kind);
extern int func_ov000_021b318c(int a, int b, int id, int kind);

#define W(o) (*(unsigned int *)(s + (o)))
#define ID (((Id *)(s + 0x824))->id)

static inline unsigned int roll(void) {
    data_02102c64.state = data_02102c64.multiplier * data_02102c64.state + data_02102c64.increment;
    return (unsigned int)(((u64)(unsigned int)(data_02102c64.state >> 32) * 101) >> 32);
}

void func_0201bfb4(void) {
    char *s = GetSystemWork();
    int id = func_02018a2c(s);
    int active = 0;
    int kind;

    if (W(0x820) & 0x10) {
        func_0201c224((Object *)(s + 0x810), id);
        func_02018e40(id, 1);
        func_0201a3a0();
    } else {
        if (W(0x820) & 0x80) {
            kind = 0;
        } else {
            kind = 1;
            active = 1;
        }
        if (func_02018cdc(id) && !(W(0x820) & 0x200) && !func_0201942c(id)) {
            int a = func_02018f80();
            int b = func_02018f90();
            if (func_ov000_021b318c(a, b, id, 5))
                kind = 5;
        }
        func_02018e40(id, 1);
        W(0x810) = func_0201bf80(id, kind);
    }
    if (active) {
        int chance = func_0201a170(4);
        W(0x918) = 2;
        if (W(0x820) & 0x200) {
            *(int *)(data_02104f4c + 0x938) = 0;
            W(0x814) = 1;
        } else if (chance && roll() < chance) {
            *(int *)(data_02104f4c + 0x938) = 1;
            W(0x918) = 1;
            *(unsigned int *)((char *)func_02018bc0(id) + 8) &= ~0x100;
        } else {
            *(int *)(data_02104f4c + 0x938) = 0;
            W(0x814) = 1;
        }
        ID = id;
        W(0x82c) &= ~0x1f0000;
    } else {
        W(0x820) = 0;
        W(0x814) = 0;
        W(0x918) = 0;
        ID = 0;
        func_0201967c(0);
    }
}
