#include "../game/sequence_player.h"
#include <nnsys/snd.h>
#include "../game/library_objects.h"

/* Fades the volume of the playing sequence; does nothing once it is fading out. */
void NNS_SndPlayerMoveVolume(SndHandle *handle, int volume, int frames) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    if (player->status == SND_SEQPLAYER_FADING_OUT) {
        return;
    }
    NNSi_SndFaderSet(&player->fader, volume << 8, frames);
}
