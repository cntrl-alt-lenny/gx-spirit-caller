#include <nnsys/snd_arc.h>
#include "game/library_objects.h"

extern void *NNS_SndArcGetSeqArcInfo(int idx); /* starts with the file number */
extern void *NNSi_SndSeqArcGetSeqInfo(void *seqArc, int index); /* a SndSeqArcSeqInfo, or 0 */
extern int StartSeqArc(SndHandle *handle, int playerGroup, int bankNo, int priority,
        SndSeqArcSeqInfo *info, SndSeqFile *seqArc, int seqArcNo, int index);

/* Plays sequence index of a sequence archive. 0 when something is missing or cannot start. */
int NNS_SndArcPlayerStartSeqArc(SndHandle *handle, int seqArcNo, int index) {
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
    return StartSeqArc(handle, info->playerNo, info->bankNo, info->playerPriority, info, seqArc,
        seqArcNo, index);
}
