/* SNDi_SetPlayerParam: StyleA -> 5-arg helper(6, a0,a1,a2,a3). */
#include <nitro/snd.h>

void SNDi_SetPlayerParam(int a0, int a1, int a2, int a3) {
    PushCommand_impl(6, a0, a1, a2, a3);
}
