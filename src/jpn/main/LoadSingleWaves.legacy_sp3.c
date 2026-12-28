#include "../game/library_objects.h"

extern void Snd_ResetInstrumentCursor(SndInstCursor *cursor, SndBank *bank);
extern int SND_GetNextInstData(SndBank *bank, SndInstData *inst, SndInstCursor *cursor);
extern int LoadSingleWave(SndWaveArc *waveArc, unsigned int index, unsigned int file,
    SndHeap *heap);

int LoadSingleWaves(SndWaveArc *waveArc, SndBank *bank, int slot, unsigned int file,
    SndHeap *heap) {
    SndInstCursor cursor;
    SndInstCursor first;
    SndInstData inst;

    Snd_ResetInstrumentCursor(&first, bank);
    cursor = first;
    if (bank == 0) {
        return 0;
    }
    if (SND_GetNextInstData(bank, &inst, &cursor) != 0) {
        do {
            if (inst.type == 1 && slot == inst.param.waveArcSlot) {
                if (LoadSingleWave(waveArc, inst.param.waveNo, file, heap) == 0) {
                    return 0;
                }
            }
        } while (SND_GetNextInstData(bank, &inst, &cursor) != 0);
    }
    return 1;
}
