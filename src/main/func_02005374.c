typedef union {
    unsigned int raw;
    struct { unsigned int lo:8; unsigned int f_a:4; unsigned int f_b:4; unsigned int flag:1; unsigned int high:4; unsigned int low:4; unsigned int rest:7; } b;
} bitfield_24_t;
typedef struct { char _pad0[0x24]; bitfield_24_t f_24; } obj_t;
extern int data_02102c7c[];
extern void func_02001ef4(obj_t *p, unsigned int a, unsigned int b);
extern void func_02004ef4(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
extern void func_020035e8(int *, int, int, int, int, int);
extern void func_02003400(int *, int, int, int, int, int);
void func_02005374(obj_t *a, int b, int c, int d, int e, int f) {
    unsigned int t;
    int hi;
    
    t = a->f_24.raw;
    hi = (t << 11) >> 28;
    a->f_24.raw = t | 0x10000;
    t = (t << 7) >> 28;
    data_02102c7c[4] = 1;
    data_02102c7c[1] = t;
    func_02001ef4(a, 1, 2);
    func_02004ef4((int)a, b, c, d - 1, e - 1, f, (int)&func_020035e8);
    func_02001ef4(a, 1, 1);
    func_02004ef4((int)a, b, c, d - 1, e, f, (unsigned long)func_020035e8);
    func_02001ef4(a, 2, 1);
    func_02004ef4((int)a, b, c, d - 1, e + 1, f, (int)(void *)func_020035e8);
    data_02102c7c[4] = 0;
    data_02102c7c[2] = hi;
    func_02001ef4(a, 2, 2);
    func_02004ef4((int)a, b, c, d, e, f, (int)func_02003400);
}
