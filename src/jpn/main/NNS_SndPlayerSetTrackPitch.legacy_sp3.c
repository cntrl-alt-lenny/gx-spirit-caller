#include "../game/sequence_player.h"
#include "../game/library_objects.h"

extern void Snd_WriteTrackPitch(int player, unsigned int trackMask, int pitch);

void NNS_SndPlayerSetTrackPitch(SndHandle *handle, unsigned int trackMask, int pitch) {
    SndSeqPlayer *p = handle->player;

    if (p == 0) {
        return;
    }
    Snd_WriteTrackPitch(p->playerNo, trackMask, pitch);
}
