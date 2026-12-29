#include "../game/sequence_player.h"
#include "../game/sound_files.h"
#include "../game/library_objects.h"

/* Plays sequence index of the archive seqArc, which is in memory; the bank is loaded into the
 * player's heap if it is not in memory yet. Returns 0 when there is no free player or the bank
 * cannot be loaded, else 1. */
int StartSeqArc(SndHandle *handle, int playerGroup, int bankNo, int priority,
    SndSeqArcSeqInfo *info, SndSeqFile *seqArc, int seqArcNo, int index) {
    void *bank; /* the address of the bank */
    SndSeqPlayer *player = NNSi_SndPlayerAllocSeqPlayer(handle, playerGroup, priority);

    if (player == 0) {
        return 0;
    }
    if (NNSi_SndArcLoadBank(bankNo, SND_LOAD_BANK | SND_LOAD_WAVES,
        NNSi_SndPlayerAllocHeap(playerGroup, player), 0, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(player);
        return 0;
    }
    NNSi_SndPlayerStartSeq(player, (const unsigned char *)seqArc + seqArc->dataOffset, info->offset, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->volume);
    Snd_SetChannelPriority(handle, info->channelPriority);
    NNS_SndPlayerSetSeqArcNo(handle, seqArcNo, index);
    return 1;
}
