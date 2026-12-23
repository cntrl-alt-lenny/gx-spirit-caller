/* SND_PauseSeq: StyleA -> 5-arg helper(4, a0, a1, 0, 0). */
#include <nitro/snd.h>

void SND_PauseSeq(int a0, int a1) {
    PushCommand_impl(4, a0, a1, 0, 0);
}
