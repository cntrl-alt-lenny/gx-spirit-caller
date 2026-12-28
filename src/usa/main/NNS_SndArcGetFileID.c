#include "../game/library_objects.h"

extern SndArc *gSndArcCurrent;

/* The file ID of the current archive file itself. */
void NNS_SndArcGetFileID(FsFileId *out) {
    *out = gSndArcCurrent->fileId;
}
