#include <nitro/snd.h>

void SND_UnlockChannel(int channels, int a1) {
    PushCommand_impl(27, channels, a1, 0, 0);
}
