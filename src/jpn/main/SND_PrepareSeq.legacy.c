#include <nitro/snd.h>

void SND_PrepareSeq(int player, int a1, int a2, int a3) {
    PushCommand_impl(2, player, a1, a2, a3);
}
