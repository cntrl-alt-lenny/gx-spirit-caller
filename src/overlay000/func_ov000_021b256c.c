struct Ov000State {
    char pad0[0x15c];
    unsigned : 16;
    unsigned state : 8;
    unsigned : 8;
    char pad160[8];
    unsigned : 18;
    unsigned mode : 3;
    unsigned : 11;
    unsigned pad16c;
    unsigned lowbyte : 8;
    unsigned : 24;
};

extern struct Ov000State data_ov013_021cbc3c;
extern int func_ov000_021b24d8(int value);
extern void func_ov000_021ab4ec(int idx, int val);
extern void func_ov000_021ab8f8(void);
extern void func_ov000_021af560(int a, int b, int c);
extern void func_ov000_021ab4bc(int idx, int val);
extern void func_ov000_021ab5d8(int idx, int a, int b);
extern void func_ov000_021ab688(int idx, int a, int b);

void func_ov000_021b256c(int a, int b, int c) {
    data_ov013_021cbc3c.mode = func_ov000_021b24d8(b);
    func_ov000_021ab4ec(1, 1);
    func_ov000_021ab8f8();
    func_ov000_021af560(a, b, c);
    func_ov000_021ab4bc(1, 2);
    data_ov013_021cbc3c.lowbyte = 0xff;
    func_ov000_021ab4bc(1, 1);
    func_ov000_021ab5d8(1, 1, 2);
    func_ov000_021ab688(1, 0, 0x10);
    data_ov013_021cbc3c.state = 2;
}
