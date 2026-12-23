#include "game/ov002_duel.h"

extern void func_ov002_0226ac94(void);

void func_ov002_0226acf8(int arg0, int arg1, unsigned short arg2, unsigned short arg3) {
    data_ov002_022cf16c.requestPlayer = arg0;
    data_ov002_022cf16c.requestKind = arg1;
    data_ov002_022cf16c.requestValues[0] = arg2;
    data_ov002_022cf16c.requestValues[1] = arg3;
    func_ov002_0226ac94();
}
