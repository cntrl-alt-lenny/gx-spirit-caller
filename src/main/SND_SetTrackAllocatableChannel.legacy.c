/* SND_SetTrackAllocatableChannel: StyleA -> 5-arg helper(9, a0,a1,a2,0). */
#include <nitro/snd.h>

void SND_SetTrackAllocatableChannel(int a0, int a1, int a2) {
    PushCommand_impl(9, a0, a1, a2, 0);
}
