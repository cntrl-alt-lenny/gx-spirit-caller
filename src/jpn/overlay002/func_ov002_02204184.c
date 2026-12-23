/* func_ov002_02204184: returns 1 iff `data_ov002_022d008c.f_cf8 <= 3` (unsigned). */

typedef struct {
    char         _pad[0xcf8];
    unsigned int f_cf8;
} state_022d016c_t;

extern state_022d016c_t data_ov002_022d008c;

int func_ov002_02204184(void) {
    return data_ov002_022d008c.f_cf8 <= 3;
}
