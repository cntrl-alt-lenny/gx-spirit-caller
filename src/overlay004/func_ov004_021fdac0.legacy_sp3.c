/* func_ov004_021fdac0: ask the wireless share to stop. Picks the closing state
 * that suits the current one; returns 1 if a stop was started, 0 if not. */

typedef unsigned char u8;

typedef struct {
    u8 unk_0[0xa90];
    u8 state;
    u8 prevState;
    u8 id;
    u8 connected;
    u8 unk_a94[4];
    unsigned int unk_a98;
    u8 unk_a9c[0x10];
    u8 unk_aac;
} ShareWork;

extern ShareWork *data_ov004_02293c6c;

extern void func_020a39ec(void);

int func_ov004_021fdac0(void) {
    int started;

    if (data_ov004_02293c6c->state == 1 || data_ov004_02293c6c->state == 0x14 ||
        data_ov004_02293c6c->state == 0x17 || data_ov004_02293c6c->state == 0x1a ||
        data_ov004_02293c6c->state == 0x1d) {
        data_ov004_02293c6c->state = 0x22;
        data_ov004_02293c6c->unk_aac = 0;
        started = 1;
    } else if (data_ov004_02293c6c->state == 4 || data_ov004_02293c6c->state == 5 ||
               data_ov004_02293c6c->state == 6 || data_ov004_02293c6c->state == 0xd) {
        if (data_ov004_02293c6c->state == 4 && data_ov004_02293c6c->unk_a98 < 6) {
            return 0;
        }
        func_020a39ec();
        data_ov004_02293c6c->state = 0x10;
        data_ov004_02293c6c->unk_aac = 2;
        started = 1;
    } else if (data_ov004_02293c6c->state == 9 || data_ov004_02293c6c->state == 0xa) {
        data_ov004_02293c6c->state = 0x20;
        started = 1;
    } else if (data_ov004_02293c6c->state == 0xc) {
        data_ov004_02293c6c->state = 0x22;
        started = 1;
    } else if (data_ov004_02293c6c->state == 2) {
        started = 0;
    } else if (data_ov004_02293c6c->state == 3) {
        /* Guess: the compiler folds this test into the else, so the original
         * code does not show which state it checked. Without a further test
         * here the compiler drops the state 2 test, which the original keeps. */
        started = 0;
    } else {
        started = 0;
    }

    return started;
}
