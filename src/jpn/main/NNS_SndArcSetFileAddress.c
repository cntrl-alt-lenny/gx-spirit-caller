#include "../game/library_objects.h"

void NNS_SndArcSetFileAddress(unsigned int index, void *address) {
    SndArcFat *fat = gSndArcCurrent->fat;

    fat->files[index].address = address;
}
