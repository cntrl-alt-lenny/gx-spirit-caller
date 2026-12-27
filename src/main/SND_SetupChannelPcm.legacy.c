#include <nitro/snd.h>

void SND_SetupChannelPcm(int channel, int format, int data, int a3, int a4, int words, int a6,
    int a7, int a8,
    int a9) {
    PushCommand_impl(14, channel | (a8 << 16), data, words | ((a6 << 24) | (a7 << 22)), a4 |
        ((a3 << 26) |
        (format << 24) | (a9 << 16)));
}
