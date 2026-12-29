#include "../game/sound_commands.h"
#include "../game/sound_files.h"

struct SndWaveArc;

void WaveArcTableDisposeCallback(void *memory, int size, int arc, int file) {
    DisposeCallback(memory, arc, file);
    SND_DestroyWaveArc(memory);
}
