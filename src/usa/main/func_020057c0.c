/* func_020057c0: store-arg + zero-4-fields helper. Simple struct-init. */

typedef struct {
    void *f_0;
    char  _pad[0xb68];
    int   f_b6c;
    int   f_b70;
    int   f_b74;
    int   f_b78;
} state_020057dc_t;

extern state_020057dc_t data_02103fcc;

void func_020057c0(void *arg) {
    data_02103fcc.f_0 = arg;
    data_02103fcc.f_b6c = 0;
    data_02103fcc.f_b70 = 0;
    data_02103fcc.f_b74 = 0;
    data_02103fcc.f_b78 = 0;
}
