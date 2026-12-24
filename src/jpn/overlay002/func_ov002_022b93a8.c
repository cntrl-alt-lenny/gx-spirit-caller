#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int func_ov002_022bdd80(int a);
extern char data_ov002_022cf0cc[];

int func_ov002_022b93a8(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int r5 = arg1;
    if (Card_IsMonster(arg1) == 0) {
        if (arg3 >= 0 && arg4 >= 0) {
            int off = (arg3 & 1) * 0x868;
            unsigned int val = *(unsigned int *)((char *)data_ov002_022cf0cc + off + arg4 * 20);
            if (!((val >> 10) & 1))
                r5 = 0x1362;
        }
    }

    int result = func_ov002_022bdd80(r5);
    if (arg2 == 0)
        return result;
    if (result != 0)
        return result;
    return func_ov002_022bdd80(0xfa7);
}
