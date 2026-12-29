#include "../game/sound_files.h"
#include "../game/library_objects.h"

/* For the block of a sound archive's file table; NNS_SndArcSetup gives the archive as `arc`. */
void FatDisposeCallback(void *memory, int size, int arc, int unused) {
    ((SndArc *)arc)->fat = 0;
}
