/* func_ov015_021b2fb0: family 619c229d sibling of ov010_021b3464. */

struct D619 {
    char pad[8];
    int f8;
    int fc;
};

extern struct D619 data_ov015_021b5a80;
extern int func_0201ed20(int x, int v);
extern int func_0201ece8(int y, int v);

void func_ov015_021b2fb0(int *out0, int *out1, int x, int y) {
    *out0 = func_0201ed20(x, data_ov015_021b5a80.f8);
    *out1 = func_0201ece8(y, data_ov015_021b5a80.fc);
}
