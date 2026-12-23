/* func_ov002_0225930c: guarded constant return. */

typedef struct {
    char         _pad0[0xd50];
    int          f_d50;
    char         _pad1[0x10];
    int          f_d64;
} state_ov002_022593f4_t;

extern state_ov002_022593f4_t data_ov002_022d008c;

int func_ov002_0225930c(void) {
    if (data_ov002_022d008c.f_d50 != 0 && data_ov002_022d008c.f_d64 == 0xb) return 1;
    return 0;
}
