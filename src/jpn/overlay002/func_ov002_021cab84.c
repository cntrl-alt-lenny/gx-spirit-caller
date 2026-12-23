struct State {
    unsigned short unused, a, b, packed;
    char pad[0x804];
    int active;
    int step;
};
extern struct State data_ov002_022ce870;
/* This caller supplies only r0 to these thunks; the other parameters are not set. */
extern int func_ov002_021ab784();
extern int func_ov002_021ae310();
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int func_ov002_0229c6e8(int arg);
void func_ov002_021cab84(void) {
    int a = data_ov002_022ce870.a;
    int b = data_ov002_022ce870.b;
    int low = data_ov002_022ce870.packed & 0xff;
    int high = data_ov002_022ce870.packed >> 8;
    if (data_ov002_022ce870.step == 0) {
        func_ov002_021ab784(0);
        func_ov002_021ae310(0);
        func_ov002_0229acd0(12, a, b, (unsigned short)((unsigned char)low | ((unsigned char)high << 8)));
        data_ov002_022ce870.step++;
    }
    if (func_ov002_0229c6e8(12) == 0) {
        data_ov002_022ce870.active = 0;
    }
}

