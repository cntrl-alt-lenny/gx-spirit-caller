extern void DisposeCallback(int memory, int arc, int file);
extern void SND_InvalidateBankData(int start, int end);
extern void SND_DestroyBank(void *bank);

/* The sound heap's callback for a bank file's block that is given up. */
void Snd_DisposeBank(void *memory, int size, int arc, int file) {
    DisposeCallback((int)memory, arc, file);
    SND_InvalidateBankData((int)memory, (int)memory + size);
    SND_DestroyBank(memory);
}
