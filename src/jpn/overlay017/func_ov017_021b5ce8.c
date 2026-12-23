typedef struct {
    int unused;
    unsigned int mode;
    int unused2;
    int a;
    int b;
    int unused3[2];
    int saved;
    unsigned char choices[1];
} Menu;
typedef struct { unsigned short value; unsigned short pad[3]; } Entry;
typedef struct { char pad[0x38]; void *seed; } Seed;
extern Entry data_021058ee[];
extern Entry data_021058e6[];
extern Seed data_02103fcc;
extern int func_ov017_021b636c(Menu *p);
extern int func_ov017_021b6510(int *arg);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern void func_020a985c(void *p);
extern int func_020a9828(void);
int func_ov017_021b5ce8(Menu *p) {
    unsigned char *row;
    int index;
    int value;
    int *state = (int *)p;
    switch (state[0x1a]) {
    case 0:
        func_ov017_021b636c(p);
        if (p->mode == 2) {
            row = (unsigned char *)p + p->a;
            index = p->b;
            value = (row + index)[0x20];
            if (state[0x18] != value && state[0x18] > 0) {
                if (data_021058ee[value - 1].value == 0) {
                    func_020a985c(data_02103fcc.seed);
                    data_021058e6[state[0x18]].value = func_020a9828() % 8 + 14;
                } else {
                    func_020371b8(0x43, -1, 0, 1);
                    return 0;
                }
            }
        }
        state[0] = 2;
        state[2] = 0;
        func_020371b8(0x3a, -1, 0, 1);
        break;
    case 1:
        row = (unsigned char *)p + p->a;
        index = p->b;
        value = (row + index)[0x20];
        if (state[0x18] != value)
            func_ov017_021b6510(state);
        state[0] = 2;
        state[2] = 0;
        func_020371b8(0x42, -1, 0, 1);
        break;
    }
    return 1;
}
