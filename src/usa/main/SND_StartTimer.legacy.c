/* SND_StartTimer: StyleA -> 5-arg helper(12, a0,a1,a2,a3). */
#include <nitro/snd.h>

void SND_StartTimer(int a0, int a1, int a2, int a3) {
    PushCommand_impl(12, a0, a1, a2, a3);
}
