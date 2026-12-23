/* SND_SetChannelVolume: StyleA -> 5-arg helper(20, a0,a1,a2,0). */
#include <nitro/snd.h>

void SND_SetChannelVolume(int a0, int a1, int a2) {
    PushCommand_impl(20, a0, a1, a2, 0);
}
