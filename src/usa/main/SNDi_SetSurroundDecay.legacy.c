/* SNDi_SetSurroundDecay: StyleA -> 5-arg helper(code, a0, 0, 0, 0). */
#include <nitro/snd.h>

void SNDi_SetSurroundDecay(int a0) {
    PushCommand_impl(22, a0, 0, 0, 0);
}
