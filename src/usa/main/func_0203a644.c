/* func_0203a644 - resolve a1, gate on inner, tail-call func_0203a584 */

#include <nnsys/snd_arc_info.h>

extern void *func_020394ec(int x, int mode, int a2);
extern int  func_0203a584(int a0, int a1, int a2);

int func_0203a644(int a0, int a1, int a2)
{
    int *p = NNS_SndArcGetBankInfo(a1);
    if (p == 0)
        return 0;
    if (func_020394ec(*p, 1, a2) == 0)
        return 0;
    return func_0203a584(a0, a1, a2);
}
