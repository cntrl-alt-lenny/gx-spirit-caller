/* func_0203a6e8 - resolve a1, two gated calls, return func_0203a694(...)!=0 */

#include <nnsys/snd_arc_info.h>

typedef struct {
    int            f0;
    unsigned short f4;
} Node;

extern int   func_0203953c(int x, int mode, int a2);
extern int   func_0203a694(int a0, int a1, int a2);

int func_0203a6e8(int a0, int a1, int a2)
{
    Node *p = NNS_SndArcGetSeqInfo(a1);
    if (p == 0)
        return 0;
    if (func_0203953c(p->f0, 0, a2) == 0)
        return 0;
    return func_0203a694(a0, p->f4, a2) != 0;
}
