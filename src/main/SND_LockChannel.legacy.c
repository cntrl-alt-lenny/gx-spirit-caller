/* SND_LockChannel: StyleA -> 5-arg helper(26, a0, a1, 0, 0). */
#include <nitro/snd.h>

void SND_LockChannel(int a0, int a1) {
    PushCommand_impl(26, a0, a1, 0, 0);
}
