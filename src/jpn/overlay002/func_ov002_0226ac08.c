#include "../game/ov002_duel.h"

extern void func_ov002_0226aba4(void);

void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3) {
    data_ov002_022cf08c.requestPlayer = arg0;
    data_ov002_022cf08c.requestKind = arg1;
    data_ov002_022cf08c.requestValues[0] = arg2;
    data_ov002_022cf08c.requestValues[1] = arg3;
    func_ov002_0226aba4();
}
