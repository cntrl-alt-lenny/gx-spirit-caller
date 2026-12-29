/* ForceStopSeq: stops the player's sequence at once, muting it first when it is fading out. */
#include "../game/sequence_player.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"

void ForceStopSeq(SndSeqPlayer *player) {
    if (player->status == SND_SEQPLAYER_FADING_OUT) {
        SND_SetPlayerVolume(player->playerNo, 0xfffffd2d);
    }
    SND_StopSeq(player->playerNo);
    ShutdownPlayer(player);
}
