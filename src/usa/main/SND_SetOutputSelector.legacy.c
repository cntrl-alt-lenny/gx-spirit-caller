#include "../game/sound_commands.h"
#include <nitro/snd.h>

/* Picks what the two speakers get; the last two flags keep channels 1 and 3 out of the mix. That
 * the first of them is channel 1's is a guess: the calls set and clear both together. */
void SND_SetOutputSelector(int leftSource, int rightSource, int channel1NotMixed,
    int channel3NotMixed) {
    PushCommand_impl(25, leftSource, rightSource, channel1NotMixed, channel3NotMixed);
}
