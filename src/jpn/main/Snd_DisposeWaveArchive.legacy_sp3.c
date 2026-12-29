#include "../game/sound_commands.h"
#include "../game/sound_files.h"

struct SndWaveArc;

/* The sound heap's callback for a wave archive file's block that is given up. */
void Snd_DisposeWaveArchive(void *memory, int size, int arc, int file) {
    DisposeCallback(memory, arc, file);
    SND_InvalidateWaveData((int)memory, (int)memory + size);
    SND_DestroyWaveArc(memory);
}
