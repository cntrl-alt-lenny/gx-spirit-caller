#include <nitro/snd.h>

void SND_SetupChannelPcm(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9) {
    PushCommand_impl(14, a0 | (a8 << 16), a2, a5 | ((a6 << 24) | (a7 << 22)), a4 | ((a3 << 26) | (a1 << 24) | (a9 << 16)));
}
