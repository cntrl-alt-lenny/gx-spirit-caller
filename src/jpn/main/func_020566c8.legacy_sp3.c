typedef struct Owner Owner;
typedef struct { int first, second; } Pair;
struct Owner { unsigned char bytes[0x1a4]; Pair slots[6]; char tail[0x2bc]; };
extern int func_02045398(int a);
/* Original caller passes only the allocation pointer. */
extern int func_02045364();
/* This caller supplies three arguments to the argument-preserving thunk. */
extern void *func_020a72e0(void *dst, int value, int size);
extern int func_0205d8d0(Owner **pp);
extern void func_02060430(int a, ...);
extern int func_02056520(Owner **pp);
extern void func_02056680(void **a0);
extern void func_020552ac(void);
extern int func_020552bc(void);
extern void func_020a985c(void *p);
extern char data_020ffe60[];
#define I(o) (*(int *)((char *)p + (o)))
int func_020566c8(Owner **out, int a, int b) {
    Owner *p;
    int i;
    int result;
    *out = 0;
    p = (Owner *)func_02045398(0x490);
    if (p == 0) return 1;
    func_020a72e0(p, 0, 0x490);
    p->bytes[0] = 0;
    I(0x418) = 0;
    I(0x100) = 1;
    I(0x104) = 0;
    I(0x108) = 0;
    I(0x10c) = 0;
    I(0x46c) = a;
    I(0x470) = b;
    if (func_0205d8d0(&p) == 0) {
        func_02045364((int)p);
        p = 0;
        return 1;
    }
    I(0x420) = 0;
    for (i = 0; i < 6; i++) {
        p->slots[i].first = 0;
        p->slots[i].second = 0;
    }
    I(0x460) = 0;
    func_02060430((int)&p, data_020ffe60);
    result = func_02056520(&p);
    if (result != 0) {
        func_02056680((void **)&p);
        return result;
    }
    func_020552ac();
    func_020a985c((void *)func_020552bc());
    *out = p;
    return 0;
}



