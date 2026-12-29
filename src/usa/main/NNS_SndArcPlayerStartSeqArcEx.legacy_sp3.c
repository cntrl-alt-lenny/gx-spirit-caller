#include "../game/sequence_player.h"
#include "../game/sound_files.h"
#include <nnsys/snd_arc.h>

/*
 * NNS_SndArcGetSeqArcInfo  starts with the file number
 * NNSi_SndSeqArcGetSeqInfo  a SndSeqArcSeqInfo, or 0
 */

#include "../game/library_objects.h"

/* Like NNS_SndArcPlayerStartSeqArc; a negative player group, bank or priority takes the
 * sequence's own. */
int NNS_SndArcPlayerStartSeqArcEx(SndHandle *handle, int playerGroup, int bankNo, int priority,
    int seqArcNo, int index) {
    unsigned int *arcInfo = NNS_SndArcGetSeqArcInfo(seqArcNo);

    if (arcInfo == 0) {
        return 0;
    }
    void *seqArc = NNS_SndArcGetFileAddress(*arcInfo);
    if (seqArc == 0) {
        return 0;
    }
    SndSeqArcSeqInfo *info = NNSi_SndSeqArcGetSeqInfo(seqArc, index);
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
    return StartSeqArc(handle, playerGroup, bankNo, priority, info, seqArc, seqArcNo, index);
}
