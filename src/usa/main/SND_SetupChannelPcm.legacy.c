#include "../game/sound_commands.h"
#include <nitro/snd.h>

/* loop: 1 loops, 2 plays once. words counts 4-byte words. */
void SND_SetupChannelPcm(int channel, int format, int data, int loop, int loopStart, int words,
    int volume, int volumeShift, int timer,
    int pan) {
    PushCommand_impl(14, channel | (timer << 16), data, words | ((volume << 24) |
        (volumeShift << 22)), loopStart |
        ((loop << 26) |
        (format << 24) | (pan << 16)));
}
