#include "../game/sequence_player.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"

void Snd_SetTempoRatio(SndHandle *handle, int ratio) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    SND_SetPlayerTempoRatio(player->playerNo, ratio);
}
