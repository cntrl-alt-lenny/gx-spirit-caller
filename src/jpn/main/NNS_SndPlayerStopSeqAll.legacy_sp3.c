#include "../game/sound_players.h"
#include "../game/sequence_player.h"
#include "../game/library_objects.h"

#define SEQ_PLAYER_COUNT 16

void NNS_SndPlayerStopSeqAll(int frames) {
    int i;
    SndSeqPlayer *player = gSndSeqPlayers;

    for (i = 0; i < SEQ_PLAYER_COUNT; i++) {
        if (player->status != SND_SEQPLAYER_STOPPED) {
            NNSi_SndPlayerStopSeq(player, frames);
        }
        player++;
    }
}
