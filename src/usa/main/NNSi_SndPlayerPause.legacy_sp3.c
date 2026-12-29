#include "../game/sequence_player.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"

void NNSi_SndPlayerPause(SndSeqPlayer *player, int paused) {
    if (player == 0) {
        return;
    }
    if (paused == player->paused) {
        return;
    }
    SND_PauseSeq(player->playerNo, paused);
    player->paused = paused;
}
