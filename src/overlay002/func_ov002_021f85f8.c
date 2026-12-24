/* func_ov002_021f85f8: when the pending flag (ce288+1460) is clear, run the
 * default handler (021f4a4c) first, then forward to func_ov002_021fab74. */
#include "ov002_core.h"
extern void func_ov002_021f4a4c(void *a, int);
extern int func_ov002_021fab74(void *a, int b);
int func_ov002_021f85f8(void *arg0, int arg1) {
    if (*(int *)(data_ov002_022ce288 + 1460) == 0)
        func_ov002_021f4a4c(arg0, arg1);
    return func_ov002_021fab74(arg0, arg1);
}
