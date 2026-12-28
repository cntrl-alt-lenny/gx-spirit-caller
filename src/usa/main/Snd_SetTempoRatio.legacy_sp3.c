#include "../game/library_objects.h"

extern void SND_SetPlayerTempoRatio(int a, int b);

void Snd_SetTempoRatio(SndHandle *handle, int ratio) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    SND_SetPlayerTempoRatio(player->playerNo, ratio);
}
