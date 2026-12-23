/* SND_UnlockChannel: StyleA -> 5-arg helper(27, a0, a1, 0, 0). */
#include <nitro/snd.h>

void SND_UnlockChannel(int a0, int a1) {
    PushCommand_impl(27, a0, a1, 0, 0);
}
