#include "../game/sequence_player.h"
#include "../game/sound_files.h"
#include "../game/library_objects.h"

/* Plays a sequence; it and its bank are loaded into the player's heap if they are not in memory
 * yet. Returns 0 when there is no free player or a file cannot be loaded, else 1. */
int StartSeq(SndHandle *handle, int playerGroup, int bankNo, int priority, SndSeqInfo *info,
    int seqNo) {
    SndSeqFile *seqFile;
    void *bank; /* the address of the bank */
    SndSeqPlayer *player = NNSi_SndPlayerAllocSeqPlayer(handle, playerGroup, priority);
    SndHeap *heap;

    if (player == 0) {
        return 0;
    }
    heap = NNSi_SndPlayerAllocHeap(playerGroup, player);
    if (NNSi_SndArcLoadBank(bankNo, SND_LOAD_BANK | SND_LOAD_WAVES, heap, 0, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(player);
        return 0;
    }
    if (NNSi_SndArcLoadSeq(seqNo, SND_LOAD_SEQ, heap, 0, &seqFile) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(player);
        return 0;
    }
    NNSi_SndPlayerStartSeq(player, (const unsigned char *)seqFile + seqFile->dataOffset, 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->volume);
    Snd_SetChannelPriority(handle, info->channelPriority);
    NNS_SndPlayerSetSeqNo(handle, seqNo);
    return 1;
}
