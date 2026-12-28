#include <nnsys/snd_arc_info.h>
#include "../game/sound.h"

/* Loads a sequence, its bank and its wave archives into a request. Returns 0 on failure. */
int Sound_LoadSequence(SoundLoadRequest *request, int seqNo, int flags) {
    SoundSeqInfo *seqInfo = NNS_SndArcGetSeqInfo(seqNo);

    if (seqInfo == 0) {
        return 0;
    }
    if (Sound_LoadArchiveFile(seqInfo->fileId, SOUND_BLOCK_TYPE_SEQ, flags) == 0) {
        return 0;
    }
    return Sound_LoadBank(request, seqInfo->bankNo, flags) != 0;
}
