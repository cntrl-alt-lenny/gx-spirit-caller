typedef unsigned long long u64;
typedef struct { u64 state; u64 multiplier; u64 increment; } RandomState;
typedef struct {
    void *result;
    char pad[0x14];
    unsigned int value : 16;
    unsigned int flags : 16;
} Object;
typedef struct { unsigned int id : 8; unsigned int rest : 24; } Id;
extern RandomState data_02102b84;
extern char data_02104e6c[];
extern char *GetSystemWork(void);
/* This caller uses the ID returned through the thunk from func_02019668. */
extern int func_020189f8(void *p);
extern int func_02018ca8(int p0);
extern void func_02018e0c(int a0, int v);
extern int func_02018f4c(void);
extern int func_02018f5c(void);
extern int func_020193f8(int id);
extern void func_02019648(int value);
extern int func_0201a13c(int a);
extern void func_0201a36c(void);
extern void *func_0201bf40(int a, int b);
extern void func_0201c1d0(Object *obj, int kind);
extern int func_ov000_021b30a0(int a, int b, int id, int kind);

#define W(o) (*(unsigned int *)(s + (o)))
#define ID (((Id *)(s + 0x824))->id)

static inline unsigned int roll(void) {
    data_02102b84.state = data_02102b84.multiplier * data_02102b84.state + data_02102b84.increment;
    return (unsigned int)(((u64)(unsigned int)(data_02102b84.state >> 32) * 101) >> 32);
}

void func_0201bf74(void) {
    char *s = GetSystemWork();
    int id = func_020189f8(s);
    int active = 0;
    int kind;

    if (W(0x820) & 0x10) {
        func_0201c1d0((Object *)(s + 0x810), id);
        func_02018e0c(id, 1);
        func_0201a36c();
    } else {
        if (W(0x820) & 0x80) {
            kind = 0;
        } else {
            kind = 1;
            active = 1;
        }
        if (func_02018ca8(id) && !(W(0x820) & 0x200) && !func_020193f8(id)) {
            int a = func_02018f4c();
            int b = func_02018f5c();
            if (func_ov000_021b30a0(a, b, id, 5))
                kind = 5;
        }
        func_02018e0c(id, 1);
        ((Object *)(s + 0x810))->result = func_0201bf40(id, kind);
    }
    if (active) {
        int chance = func_0201a13c(4);
        W(0x918) = 2;
        if (W(0x820) & 0x200) {
            *(int *)(data_02104e6c + 0x938) = 0;
            W(0x814) = 1;
        } else if (chance && roll() < chance) {
            *(int *)(data_02104e6c + 0x938) = 1;
            W(0x918) = 1;
        } else {
            *(int *)(data_02104e6c + 0x938) = 0;
            W(0x814) = 1;
        }
        ID = id;
        W(0x82c) &= ~0x1f0000;
    } else {
        W(0x820) = 0;
        W(0x814) = 0;
        W(0x918) = 0;
        ID = 0;
        func_02019648(0);
    }
}
