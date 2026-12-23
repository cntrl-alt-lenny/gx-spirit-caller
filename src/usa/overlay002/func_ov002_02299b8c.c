/* func_ov002_02299b8c: run the current step handler of the 022cd444 sequence.
 * Returns 1 when there is no handler left or the 0xd34 flag is set after a
 * step completes, 0 otherwise. */

struct Duel {
    char pad0[0xcec];
    int player;        /* 0xcec */
    char pad1[0x8];
    int phase;         /* 0xcf8 */
    char pad2[0x38];
    int interrupt;     /* 0xd34 */
};

struct Seq {
    int player;
    int step;
    int sub;
};

extern struct Duel data_ov002_022d008c;
extern struct Seq data_ov002_022cd444;
extern int (*data_ov002_022cb8dc[])(void);

int func_ov002_02299b8c(void) {
    data_ov002_022cd444.player = data_ov002_022d008c.player;
    if (data_ov002_022cd444.step == 0 && data_ov002_022d008c.phase == 4) {
        data_ov002_022cd444.step = 7;
    }
    if (data_ov002_022cb8dc[data_ov002_022cd444.step] != 0) {
        if (data_ov002_022cb8dc[data_ov002_022cd444.step]()) {
            data_ov002_022cd444.sub = 0;
            data_ov002_022cd444.step++;
            if (data_ov002_022d008c.interrupt != 0) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}
