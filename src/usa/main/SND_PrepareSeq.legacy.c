#include "../game/sound_commands.h"
#include <nitro/snd.h>

/* data and bank are the addresses of the sequence data and of the bank; offset is where in the
 * data it starts. */
void SND_PrepareSeq(int player, const unsigned char *data, int offset, void *bank) {
    PushCommand_impl(2, player, (int)data, offset, (int)bank);
}
