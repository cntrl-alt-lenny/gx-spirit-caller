#include "../game/sound.h"

extern void *NNS_SndArcGetSeqArcInfo(int idx);

/* Loads a sequence archive's file. request is not used. Returns 0 on failure. */
int Sound_LoadSequenceArchive(SoundLoadRequest *request, int seqArcNo, int flags) {
    SoundSeqArcInfo *info = NNS_SndArcGetSeqArcInfo(seqArcNo);

    if (info == 0) {
        return 0;
    }
    return Sound_LoadArchiveFile(info->fileId, SOUND_BLOCK_TYPE_SEQARC, flags) != 0;
}
