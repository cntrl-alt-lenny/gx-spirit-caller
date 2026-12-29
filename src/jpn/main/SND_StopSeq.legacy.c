#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_StopSeq(int player) {
    PushCommand_impl(1, player, 0, 0, 0);
}
