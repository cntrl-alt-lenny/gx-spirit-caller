#include <nitro/snd.h>

void SND_LockChannel(int channels, int a1) {
    PushCommand_impl(26, channels, a1, 0, 0);
}
