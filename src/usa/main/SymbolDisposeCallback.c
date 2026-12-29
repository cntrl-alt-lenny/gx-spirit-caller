#include "../game/sound_files.h"
#include "../game/library_objects.h"

/* The sound heap calls it when the memory with an archive's symbol block goes. */
void SymbolDisposeCallback(void *memory, int size, int arc, int unused) {
    ((SndArc *)arc)->symbols = 0;
}
