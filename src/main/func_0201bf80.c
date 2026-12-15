extern int func_0201ad90(void);
extern int func_02018f80(void);
extern int func_02018f90(void);
/* The original encodes a call to unnamed address 0x021b3130 with four arguments. */
extern void func_ov000_021b3130(int, int, int, int);

void func_0201bf80(int a, int b) {
    int x;
    int y;
    func_0201ad90();
    x = func_02018f80();
    y = func_02018f90();
    func_ov000_021b3130(x, y, a, b);
}
