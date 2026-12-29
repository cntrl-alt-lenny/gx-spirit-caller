#include "../game/sequence_player.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"

extern const short gSndVolumeTenthDb[128]; /* tenths of a decibel for a volume of 0 to 127 */

void Snd_SetHandleTrackVolume(SndHandle *handle, int tracks, int volume) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    SND_SetTrackVolume(player->playerNo, tracks, gSndVolumeTenthDb[volume]);
}
