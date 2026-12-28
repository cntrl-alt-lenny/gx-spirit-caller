#include <nitro/fs.h>
#include "../game/library_objects.h"

struct FsFile;
extern SndArc *gSndArcCurrent;
extern int NNS_SndArcSetup(SndArc *arc, SndHeap *heap, int loadSymbols);
extern int FS_ConvertPathToFileID(FsFileId *id, const char *path);
extern int FS_OpenFileFast(struct FsFile *file, FsFileId id);

/* Opens a sound archive and makes it the current one. */
void NNS_SndArcInit(SndArc *arc, const char *path, SndHeap *heap, int loadSymbols) {
    arc->info = 0;
    arc->fat = 0;
    arc->symbols = 0;
    if (FS_ConvertPathToFileID(&arc->fileId, path) == 0) {
        return;
    }
    FS_InitFile(arc->file);
    if (FS_OpenFileFast((struct FsFile *)arc->file, arc->fileId) == 0) {
        return;
    }
    arc->fileOpen = 1;
    if (NNS_SndArcSetup(arc, heap, loadSymbols) != 0) {
        gSndArcCurrent = arc;
    }
}
