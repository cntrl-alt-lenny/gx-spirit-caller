#include <nitro/snd.h>

void SND_SetChannelVolume(int channels, int volume, int a2) {
    PushCommand_impl(20, channels, volume, a2, 0);
}
