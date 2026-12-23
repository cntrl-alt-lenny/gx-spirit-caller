typedef struct {
    char pad[0xb84];
    int f_b84, f_b88;
    char pad_b8c[0x14];
    int f_ba0;
    char pad_ba4[0xc];
    int f_bb0, f_bb4;
    char pad_bb8[4];
    int f_bbc, f_bc0, f_bc4, f_bc8;
    char pad_bcc[0x6c];
    int f_c38, f_c3c, f_c40, f_c44, f_c48;
} State;
extern State data_02103fcc;
/* Original caller supplies a and zero and consumes r0; existing callee C loses the return. */
extern int func_02011ab8(int a, int b);
void func_020124c0(int a, int b, int c) {
    data_02103fcc.f_ba0 = 0;
    data_02103fcc.f_bbc = 0;
    data_02103fcc.f_bc0 = a;
    data_02103fcc.f_bc4 = 0;
    data_02103fcc.f_bc8 = func_02011ab8(a, 0);
    data_02103fcc.f_bb0 = 0;
    data_02103fcc.f_bb4 = -1;
    data_02103fcc.f_c3c = 0;
    data_02103fcc.f_c48 = 2;
    data_02103fcc.f_c40 = 0;
    data_02103fcc.f_c44 = 1;
    data_02103fcc.f_c38 = 0;
    data_02103fcc.f_b88 = b;
    data_02103fcc.f_b84 = c;
}


