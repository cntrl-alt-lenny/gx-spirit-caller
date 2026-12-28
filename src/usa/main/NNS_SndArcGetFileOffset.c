#include "../game/library_objects.h"

extern SndArc *gSndArcCurrent;

/* The position of a file in the current archive; 0 for a number it does not have. */
unsigned int NNS_SndArcGetFileOffset(unsigned int file) {
    SndArcFat *fat = (SndArcFat *)gSndArcCurrent->fat;

    if (file >= fat->count) {
        return 0;
    }
    return fat->files[file].offset;
}
