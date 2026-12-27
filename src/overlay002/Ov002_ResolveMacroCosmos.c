/* Ov002_ResolveMacroCosmos: 0 while paused (d016c+208 bit0) or arg0 has no timer
 * (u16 +12); else delegate to Ov002_ResolveSummonNamedListChoice (arg1 passed through). */
#include "ov002_core.h"
extern int Ov002_ResolveSummonNamedListChoice(void *effect, int previous);
int Ov002_ResolveMacroCosmos(void *arg0, int arg1) {
    if (*(int *)(data_ov002_022d016c + 208) & 1) return 0;
    if (*(u16 *)((char *)arg0 + 12) == 0) return 0;
    return Ov002_ResolveSummonNamedListChoice(arg0, arg1);
}
