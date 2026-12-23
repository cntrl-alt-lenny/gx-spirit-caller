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

extern struct Ov000State gOv013_Work;
extern int func_ov000_021b23ec(int value);
extern void func_ov000_021ab40c(int idx, int val);
extern void func_ov000_021ab818(void);
extern void func_ov000_021af474(int a, int b, int c);
extern void func_ov000_021ab3dc(int idx, int val);
extern void func_ov000_021ab4f8(int idx, int a, int b);
extern void func_ov000_021ab5a8(int idx, int a, int b);

void func_ov000_021b2480(int a, int b, int c) {
    gOv013_Work.mode = func_ov000_021b23ec(b);
    func_ov000_021ab40c(1, 1);
    func_ov000_021ab818();
    func_ov000_021af474(a, b, c);
    func_ov000_021ab3dc(1, 2);
    gOv013_Work.lowbyte = 0xff;
    func_ov000_021ab3dc(1, 1);
    func_ov000_021ab4f8(1, 1, 2);
    func_ov000_021ab5a8(1, 0, 0x10);
    gOv013_Work.state = 2;
}
