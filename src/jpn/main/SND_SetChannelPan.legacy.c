/* SND_SetChannelPan: StyleA -> 5-arg helper(21, a0, a1, 0, 0). */
#include <nitro/snd.h>

void SND_SetChannelPan(int a0, int a1) {
    PushCommand_impl(21, a0, a1, 0, 0);
}
