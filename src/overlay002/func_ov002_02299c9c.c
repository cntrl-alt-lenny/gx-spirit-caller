/* func_ov002_02299c9c: run the current step handler of the 022cd524 sequence.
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

extern struct Duel data_ov002_022d016c;
extern struct Seq data_ov002_022cd524;
extern int (*data_ov002_022cb9dc[])(void);

int func_ov002_02299c9c(void) {
    data_ov002_022cd524.player = data_ov002_022d016c.player;
    if (data_ov002_022cd524.step == 0 && data_ov002_022d016c.phase == 4) {
        data_ov002_022cd524.step = 7;
    }
    if (data_ov002_022cb9dc[data_ov002_022cd524.step] != 0) {
        if (data_ov002_022cb9dc[data_ov002_022cd524.step]()) {
            data_ov002_022cd524.sub = 0;
            data_ov002_022cd524.step++;
            if (data_ov002_022d016c.interrupt != 0) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}
