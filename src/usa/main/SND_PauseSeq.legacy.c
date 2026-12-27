#include <nitro/snd.h>

void SND_PauseSeq(int player, int paused) {
    PushCommand_impl(4, player, paused, 0, 0);
}
