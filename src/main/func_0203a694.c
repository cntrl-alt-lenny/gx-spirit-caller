/* func_0203a694 - resolve a1, gate on inner, tail-call func_0203a5d4 */

#include <nnsys/snd_arc_info.h>

extern void *func_0203953c(int x, int mode, int a2);
extern int  func_0203a5d4(int a0, int a1, int a2);

int func_0203a694(int a0, int a1, int a2)
{
    int *p = NNS_SndArcGetBankInfo(a1);
    if (p == 0)
        return 0;
    if (func_0203953c(*p, 1, a2) == 0)
        return 0;
    return func_0203a5d4(a0, a1, a2);
}
