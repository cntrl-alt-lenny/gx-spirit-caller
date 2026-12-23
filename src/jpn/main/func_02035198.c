/* func_02035198: gated dual-counter inc. If TOP bit of global->f_12
 * (halfword) is set, increment global->f_6 (halfword) and global->f_54
 * (word); else return.
 */

typedef struct {
    char           _pad0[0x6];
    unsigned short f_6;
    char           _pad1[0xa];
    unsigned short f_12;
    char           _pad2[0x40];
    unsigned int   f_54;
} state_020351e8_t;

extern state_020351e8_t data_0219b200;

void func_02035198(void) {
    if ((data_0219b200.f_12 & 0x8000u) == 0) return;
    data_0219b200.f_6++;
    data_0219b200.f_54++;
}
