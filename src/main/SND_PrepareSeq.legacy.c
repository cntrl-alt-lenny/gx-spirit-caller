/* SND_PrepareSeq: StyleA -> 5-arg helper(2, a0,a1,a2,a3). */
#include <nitro/snd.h>

void SND_PrepareSeq(int a0, int a1, int a2, int a3) {
    PushCommand_impl(2, a0, a1, a2, a3);
}
