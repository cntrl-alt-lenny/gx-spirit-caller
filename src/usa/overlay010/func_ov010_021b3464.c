/* func_ov010_021b3464: family 619c229d — write func_0201ed20(x,
 * data->f8) to *out0 and func_0201ece8(y, data->fc) to *out1. The base
 * pool is reloaded per access (the first call clobbers it).
 */

struct D619 {
    char pad[8];
    int f8;
    int fc;
};

extern struct D619 data_ov010_021b8960;
extern int func_0201ed20(int x, int v);
extern int func_0201ece8(int y, int v);

void func_ov010_021b3464(int *out0, int *out1, int x, int y) {
    *out0 = func_0201ed20(x, data_ov010_021b8960.f8);
    *out1 = func_0201ece8(y, data_ov010_021b8960.fc);
}
