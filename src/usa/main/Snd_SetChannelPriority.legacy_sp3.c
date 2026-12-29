#include "../game/sequence_player.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"

void Snd_SetChannelPriority(SndHandle *handle, int priority) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    SND_SetPlayerChannelPriority(player->playerNo, priority);
}
