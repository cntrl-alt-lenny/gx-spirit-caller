/* func_ov002_022591b4: returns `data->f_d4c ? data->f_d48 : 0` (test-and-load
 * variant on the same struct rather than null-deref through a pointer).
 */

typedef struct {
    char _pad_d48[0xd48];
    int  f_d48;
    int  f_d4c;
} state_022d016c_t;

extern state_022d016c_t data_ov002_022d008c;

int func_ov002_022591b4(int unused0) {
    return data_ov002_022d008c.f_d4c ? data_ov002_022d008c.f_d48 : 0;
}
