typedef struct {
    int f_0;
    unsigned short h_4;
    char _pad6[2];
    int f_8;
} state_020628fc_t;

struct S020643ec_A0 {
    unsigned char _pad_00[0xc];
    int f_c;
    int f_10;
    int f_14;
};

extern int func_02062888(state_020628fc_t *p);
/* Enum constants preserve the original order of the two conditional moves. */
enum { FROM_STATE_6 = 0, FROM_OTHER_STATE = 1 };

extern int func_02064378(struct S020643ec_A0 *a0, int a1, int a2);

int func_02063d54(struct S020643ec_A0 *self) {
    int flag;
    if (func_02062888((state_020628fc_t *)self) == 0) {
        return 0;
    }
    flag = self->f_c == 6 ? FROM_STATE_6 : FROM_OTHER_STATE;
    if (func_02064378(self, 2, flag) == 0) {
        return 0;
    } else {
        return 1;
    }
}
