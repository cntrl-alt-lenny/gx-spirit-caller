#include <nnsys/snd_arc.h>

#include "game/library_objects.h"

extern void *NNS_SndArcGetSeqArcInfo(int idx); /* starts with the file number */
extern void *NNSi_SndSeqArcGetSeqInfo(void *seqArc, int index); /* a SndSeqArcSeqInfo, or 0 */
extern int StartSeqArc(SndHandle *handle, int playerGroup, int bankNo, int priority,
    SndSeqArcSeqInfo *info, SndSeqFile *seqArc, int seqArcNo, int index);

/* Like NNS_SndArcPlayerStartSeqArc; a negative player group, bank or priority takes the
 * sequence's own. */
int NNS_SndArcPlayerStartSeqArcEx(SndHandle *handle, int playerGroup, int bankNo, int priority,
    int seqArcNo, int index) {
    unsigned int *arcInfo = NNS_SndArcGetSeqArcInfo(seqArcNo);

    if (arcInfo == 0) {
        return 0;
    }
    void *seqArc = (void *)NNS_SndArcGetFileAddress(*arcInfo);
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
