/* ForceStopSeq: stops the player's sequence at once, muting it first when it is fading out. */
#include "../game/library_objects.h"

extern void SND_SetPlayerVolume(int player, int volume);
extern void SND_StopSeq(int player);
extern void ShutdownPlayer(SndSeqPlayer *player);

void ForceStopSeq(SndSeqPlayer *player) {
    if (player->status == SND_SEQPLAYER_FADING_OUT) {
        SND_SetPlayerVolume(player->playerNo, 0xfffffd2d);
    }
    SND_StopSeq(player->playerNo);
    ShutdownPlayer(player);
}
