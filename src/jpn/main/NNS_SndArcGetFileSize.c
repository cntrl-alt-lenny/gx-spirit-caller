#include "../game/sound_files.h"
#include "../game/library_objects.h"

/* 0 for a number the current archive does not have. */
unsigned int NNS_SndArcGetFileSize(unsigned int file) {
    SndArcFat *fat = (SndArcFat *)gSndArcCurrent->fat;

    if (file >= fat->count) {
        return 0;
    }
    return fat->files[file].size;
}
