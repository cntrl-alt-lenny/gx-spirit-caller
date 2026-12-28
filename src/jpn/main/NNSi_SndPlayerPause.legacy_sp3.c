#include "../game/library_objects.h"

extern void SND_PauseSeq(int player, int paused);

void NNSi_SndPlayerPause(SndSeqPlayer *player, int paused) {
    if (player == 0) {
        return;
    }
    if (paused == player->unk2e) {
        return;
    }
    SND_PauseSeq(player->playerNo, paused);
    player->unk2e = paused;
}
