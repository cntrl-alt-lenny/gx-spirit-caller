#include "../game/sound_commands.h"
#include <nitro/snd.h>

/* format: 1 for 8-bit samples. The five options are packed into one word of the command. */
void SND_SetupCapture(int capture, int format, int buffer, int words, int loop, int optionBit28,
    int optionBit27) {
    PushCommand_impl(17, buffer, words, (capture << 31) | (format << 30) | (loop << 29) |
        (optionBit28 << 28) | (optionBit27 << 27), 0);
}
