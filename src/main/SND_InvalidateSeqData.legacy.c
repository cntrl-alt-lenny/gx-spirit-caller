/* SND_InvalidateSeqData: StyleA -> 5-arg helper(30, a0, a1, 0, 0). */
#include <nitro/snd.h>

void SND_InvalidateSeqData(int a0, int a1) {
    PushCommand_impl(30, a0, a1, 0, 0);
}
