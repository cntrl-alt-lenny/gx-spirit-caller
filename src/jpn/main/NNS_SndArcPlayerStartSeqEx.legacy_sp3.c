#include <nnsys/snd_arc_info.h>

#include "../game/library_objects.h"

extern int StartSeq(SndHandle *handle, int playerGroup, int bankNo, int priority, SndSeqInfo *info,
    int seqNo);

/* Plays a sequence; a negative player group, bank or priority takes the sequence's own. */
int NNS_SndArcPlayerStartSeqEx(SndHandle *handle, int playerGroup, int bankNo, int priority,
    int seqNo) {
    SndSeqInfo *info = NNS_SndArcGetSeqInfo(seqNo);

    if (info == 0) {
        return 0;
    }
    if (priority < 0) {
        priority = info->playerPriority;
    }
    if (bankNo < 0) {
        bankNo = info->bankNo;
    }
    if (playerGroup < 0) {
        playerGroup = info->playerNo;
    }
    return StartSeq(handle, playerGroup, bankNo, priority, info, seqNo);
}
