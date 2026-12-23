/* SND_StartPreparedSeq: StyleA -> 5-arg helper(3, a0, 0, 0, 0). */
#include <nitro/snd.h>

void SND_StartPreparedSeq(int a0) {
    PushCommand_impl(3, a0, 0, 0, 0);
}
