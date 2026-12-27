#include <nitro/cps_soc.h>

extern void func_02070e90(int a, int b, int c);
extern int resolve_common(int name, int type, int id, int out, int capacity);

int resolve_sub(int name, int arg1, int arg2) {
    int r;

    if (arg1 == 0) {
        return -1;
    }
    CPS_SocUse();
    CPS_SocDatagramMode();
    func_02070e90(0, 0x35, arg1);
    r = resolve_common(name, 1, arg2, 0, 0);
    CPS_SocRelease();
    return r;
}
