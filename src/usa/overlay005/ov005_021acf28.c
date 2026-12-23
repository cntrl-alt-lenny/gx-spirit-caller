/* func_ov005_021acf28: store two args into adjacent fields, return 1. */

typedef struct {
    char _pad[0x8];
    int  f_8;
    int  f_c;
} ov005_1e4c_t;

extern ov005_1e4c_t data_ov005_021b1d4c;

int func_ov005_021acf28(int a, int b) {
    data_ov005_021b1d4c.f_8 = a;
    data_ov005_021b1d4c.f_c = b;
    return 1;
}
