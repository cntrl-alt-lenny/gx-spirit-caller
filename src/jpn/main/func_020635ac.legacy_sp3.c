struct S020643ec_A0 {
    unsigned char _pad_00[0xc];
    int f_c;
    int f_10;
    int f_14;
};

/* Enum constants preserve the original order of the two conditional moves. */
enum { FROM_STATE_6 = 0, FROM_OTHER_STATE = 1 };

extern int func_02064378(struct S020643ec_A0 *a0, int a1, int a2);

int func_020635ac(struct S020643ec_A0 *a0) {
    int state = a0->f_c;
    if (state == 7) {
        return 1;
    }
    if (func_02064378(a0, 2, state == 6 ? FROM_STATE_6 : FROM_OTHER_STATE) == 0) {
        return 0;
    } else {
        return 1;
    }
}
