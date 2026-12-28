extern void DisposeCallback(int memory, int arc, int file);
extern void SND_InvalidateWaveData(int start, int end);
extern void SND_DestroyWaveArc(void *waveArc);

/* The sound heap's callback for a wave archive file's block that is given up. */
void Snd_DisposeWaveArchive(void *memory, int size, int arc, int file) {
    DisposeCallback((int)memory, arc, file);
    SND_InvalidateWaveData((int)memory, (int)memory + size);
    SND_DestroyWaveArc(memory);
}
