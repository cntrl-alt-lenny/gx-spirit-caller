#include "../game/sound_player_data.h"
#include "../game/sequence_player.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"

void Snd_SetHandleTrackVolume(SndHandle *handle, int tracks, int volume) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    SND_SetTrackVolume(player->playerNo, tracks, gSndVolumeTenthDb[volume]);
}
