#include <nitro/snd.h>

void SND_SetupCapture(int capture, int a1, int buffer, int words, int a4, int a5, int a6) {
    PushCommand_impl(17, buffer, words, (capture << 31) | (a1 << 30) | (a4 << 29) | (a5 << 28) |
        (a6 << 27), 0);
}
