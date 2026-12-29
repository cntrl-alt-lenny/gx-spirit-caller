#include "../game/sequence_player.h"
#include "../game/sound_files.h"
#include <nnsys/snd_arc.h>
#include "../game/library_objects.h"

/*
 * NNS_SndArcGetSeqArcInfo  starts with the file number
 * NNSi_SndSeqArcGetSeqInfo  a SndSeqArcSeqInfo, or 0
 */

/* Plays sequence index of a sequence archive. 0 when something is missing or cannot start. */
int NNS_SndArcPlayerStartSeqArc(SndHandle *handle, int seqArcNo, int index) {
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
    return StartSeqArc(handle, info->playerNo, info->bankNo, info->playerPriority, info, seqArc,
        seqArcNo, index);
}
