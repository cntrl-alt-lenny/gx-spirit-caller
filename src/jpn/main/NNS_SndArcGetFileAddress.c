#include <nnsys/snd_arc.h>

#include "game/library_objects.h"

extern SndArc *gSndArcCurrent;

/* Where a file of the current archive is in memory; 0 if it is not there. */
unsigned int NNS_SndArcGetFileAddress(unsigned int file) {
    SndArcFat *fat = (SndArcFat *)gSndArcCurrent->fat;

    if (file >= fat->count) {
        return 0;
    }
    return fat->files[file].address;
}
