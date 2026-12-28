#include <nitro/snd.h>

/* format: 1 for 8-bit samples. The five options are packed into one word of the command. */
void SND_SetupCapture(int capture, int format, int buffer, int words, int loop, int unk5,
    int unk6) {
    PushCommand_impl(17, buffer, words, (capture << 31) | (format << 30) | (loop << 29) |
        (unk5 << 28) | (unk6 << 27), 0);
}
