#include "game/ov002_duel.h"

typedef int (*Fn)(void);

extern Fn data_ov002_022ca998[];
extern int func_ov002_021b3ecc(int, int, int);
extern int func_ov002_022663cc(void);

int func_ov002_021b08a8(void) {
    Fn fn;
    if (func_ov002_021b3ecc(data_ov002_022cf16c.turnPlayer, 0xb, 0x151e) != 0) {
        if (func_ov002_022663cc() == 0) {
            return 0;
        }
    }
    fn = data_ov002_022ca998[data_ov002_022cf16c.turnStep];
    if (fn != 0) {
        if (fn() != 0) {
            data_ov002_022cf16c.stepState = 0;
            data_ov002_022cf16c.turnStep++;
        }
        return 0;
    }
    return 1;
}
