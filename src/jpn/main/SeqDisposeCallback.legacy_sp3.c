/* The sound heap calls it when the memory with a sequence goes: DisposeCallback drops the file's
 * address from the archive if it still is this block, and the sound processor is told. */
#include "../game/sound_commands.h"
#include "../game/sound_files.h"

void SeqDisposeCallback(void *memory, int size, int arc, int file) {
    DisposeCallback(memory, arc, file);
    SND_InvalidateSeqData((int)memory, (int)memory + size);
}
