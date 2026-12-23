typedef unsigned char u8;
typedef unsigned int u32;
extern void func_02070e5c(void);
extern void func_02070f00(void);
extern void func_02070e90(int a0, int a1, int a2);
extern u8 *func_0206fbf8(u8 *buf, int type, u32 *out);
extern int func_0206fbb8(int a0, unsigned a1, int a2, unsigned a3);
extern unsigned int func_02070348(int a, int b);
extern void func_02070e3c(void);
extern int data_0219ee0c;
extern u8 data_0219f182[];

void func_0206f418(void) {
    u8 *p;
    int base;
    func_02070e5c();
    func_02070f00();
    func_02070e90(0x44, 0x43, data_0219ee0c);
    base = (int)data_0219f182;
    p = func_0206fbf8((u8 *)base, 7, 0);
    *p++ = 0xff;
    p = (u8 *)func_0206fbb8(0, 0x12c, (int)p, (int)p - base);
    func_02070348((int)base, (int)p - base);
    func_02070e3c();
}


