/* SND_SetMasterPan: StyleA -> 5-arg helper(24, a0, 0, 0, 0). */
#include <nitro/snd.h>

void SND_SetMasterPan(int a0) {
    PushCommand_impl(24, a0, 0, 0, 0);
}
