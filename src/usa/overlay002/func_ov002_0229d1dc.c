/* func_ov002_0229d1dc: multi-global initialization. Writes halfword 0
 * to arg0+4, sets data_022d1968.f_20 = 1, data_022d1830.f_ec = 0xffff,
 * data_022d1330.f_618 = -1, data_022d1330.f_61c = -1.
 */

typedef struct {
    char         _pad0[0x4];
    unsigned short f_4;
} arg0_0229d2ec_t;

typedef struct {
    char         _pad0[0x20];
    int          f_20;
} state_a_0229d2ec_t;

typedef struct {
    char           _pad0[0xec];
    unsigned short f_ec;
} state_b_0229d2ec_t;

typedef struct {
    char         _pad0[0x618];
    int          f_618;
    int          f_61c;
} state_c_0229d2ec_t;

extern state_a_0229d2ec_t data_ov002_022d1968;
extern state_b_0229d2ec_t data_ov002_022d1830;
extern state_c_0229d2ec_t data_ov002_022d1330;

void func_ov002_0229d1dc(arg0_0229d2ec_t *p) {
    p->f_4 = 0;
    data_ov002_022d1968.f_20 = 1;
    data_ov002_022d1830.f_ec = (unsigned short)0xffffu;
    data_ov002_022d1330.f_618 = -1;
    data_ov002_022d1330.f_61c = -1;
}
