#include "game/ov002_duel.h"

extern int  func_ov002_021b9e00(int a, int b);

int func_ov002_02267f90(int arg0, int arg1, int arg2) {
    int sum = arg1 + arg2;
    if (sum <= 10) {
        if (arg0 == (data_ov002_022cf16c.turnPlayer ^ data_ov002_022cf16c.unk1d24)) {
            if (func_ov002_021b9e00(arg0, sum) != 0)
                return 0x800;
        }
    }
    return 0;
}
