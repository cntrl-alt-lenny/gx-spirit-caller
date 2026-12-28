#include "../game/library_objects.h"

extern SndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(SndHandle *a, int idx, int id);
extern SndHeap *NNSi_SndPlayerAllocHeap(int idx, SndSeqPlayer *o);
extern int NNSi_SndArcLoadBank(int bankNo, unsigned int flags, SndHeap *heap, int setAddress,
    void **out);
extern int NNSi_SndArcLoadSeq(int sequence, int flags, SndHeap *heap, int setAddress,
    SndSeqFile **out);
extern void NNSi_SndPlayerFreeSeqPlayer(void *p);
extern void NNSi_SndPlayerStartSeq(SndSeqPlayer *player, const unsigned char *data, int offset,
    void *bank);
extern void NNS_SndPlayerSetInitialVolume(SndHandle *handle, unsigned char b);
extern void Snd_SetChannelPriority(SndHandle *handle, int priority);
extern void NNS_SndPlayerSetSeqNo(SndHandle *handle, int seqNo);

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
