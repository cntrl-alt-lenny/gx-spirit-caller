/* func_ov002_02299b8c: run the current step handler of the 022cd444 sequence.
 * Returns 1 when there is no handler left or endAfterBattle is set after a
 * step completes, 0 otherwise. */
#include "../game/ov002_duel.h"

struct Seq {
    int player;
    int step;
    int sub;
};

extern struct Seq data_ov002_022cd444;
extern int (*data_ov002_022cb8dc[])(void);

int func_ov002_02299b8c(void) {
    data_ov002_022cd444.player = data_ov002_022cf08c.turnPlayer;
    if (data_ov002_022cd444.step == 0 && data_ov002_022cf08c.phase == 4) {
        data_ov002_022cd444.step = 7;
    }
    if (data_ov002_022cb8dc[data_ov002_022cd444.step] != 0) {
        if (data_ov002_022cb8dc[data_ov002_022cd444.step]()) {
            data_ov002_022cd444.sub = 0;
            data_ov002_022cd444.step++;
            if (data_ov002_022cf08c.endAfterBattle != 0) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}
