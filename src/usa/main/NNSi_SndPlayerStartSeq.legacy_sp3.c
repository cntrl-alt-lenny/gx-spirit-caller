#include <nitro/snd.h>

#include "../game/library_objects.h"

extern void SND_PrepareSeq(int player, const unsigned char *data, int offset, void *bank);
extern void SND_SetTrackAllocatableChannel(int player, int tracks, int channels);
extern void InitPlayer(SndSeqPlayer *player);

/* Gets the sequence ready on the player; it is marked playing, its start still to be sent. */
void NNSi_SndPlayerStartSeq(SndSeqPlayer *player, const unsigned char *data, int offset, void *bank) {
    SndPlayerGroup *group = player->group;

    SND_PrepareSeq(player->playerNo, data, offset, bank);
    if (group->channels != 0) {
        SND_SetTrackAllocatableChannel(player->playerNo, 0xffff, group->channels);
    }
    InitPlayer(player);
    player->commandTag = SND_GetCurrentCommandTag();
    player->startPending = 1;
    player->status = SND_SEQPLAYER_PLAYING;
}
