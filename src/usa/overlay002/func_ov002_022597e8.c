/* func_ov002_022597e8: clear `f_d48`, then store `arg + 0xd` to `f_d64`. */

typedef struct {
    char _pad_d48[0xd48];
    int  f_d48;
    char _pad_d64[0xd64 - 0xd48 - 4];
    int  f_d64;
} state_022d016c_t;

extern state_022d016c_t data_ov002_022d008c;

void func_ov002_022597e8(int arg) {
    data_ov002_022d008c.f_d48 = 0;
    data_ov002_022d008c.f_d64 = arg + 0xd;
}
