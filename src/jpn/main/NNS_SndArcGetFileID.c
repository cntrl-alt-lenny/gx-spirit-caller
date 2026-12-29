#include "../game/sound_files.h"
#include "../game/library_objects.h"

/* The file ID of the current archive file itself. */
void NNS_SndArcGetFileID(FsFileId *out) {
    *out = gSndArcCurrent->fileId;
}
