#include "../game/sound_commands.h"
#include "../game/sound_files.h"
#include "../game/library_objects.h"

void SingleWaveDisposeCallback(void *memory, int size, int waveArc, int index) {
    if (SND_GetWaveDataAddress((SndWaveArc *)waveArc, index) == (int)memory) {
        SND_SetWaveDataAddress((SndWaveArc *)waveArc, index, 0);
    }
    SND_InvalidateWaveData((int)memory, (int)memory + size);
}
