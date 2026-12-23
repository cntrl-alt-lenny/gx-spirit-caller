/* SND_StopSeq: StyleA -> 5-arg helper(1, a0, 0, 0, 0). */
#include <nitro/snd.h>

void SND_StopSeq(int a0) {
    PushCommand_impl(1, a0, 0, 0, 0);
}
