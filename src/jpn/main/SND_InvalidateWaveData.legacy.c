/* SND_InvalidateWaveData: StyleA -> 5-arg helper(code, a0, a1, 0, 0). */
#include <nitro/snd.h>

void SND_InvalidateWaveData(int a0, int a1) {
    PushCommand_impl(32, a0, a1, 0, 0);
}
