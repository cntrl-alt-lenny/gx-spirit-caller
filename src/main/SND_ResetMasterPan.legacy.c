/* SND_ResetMasterPan: StyleA -> 5-arg helper(code, -1, 0, 0, 0). */
#include <nitro/snd.h>

void SND_ResetMasterPan(void) {
    PushCommand_impl(24, -1, 0, 0, 0);
}
