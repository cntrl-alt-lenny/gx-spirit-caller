extern void DisposeCallback(void *memory, int arc, int file);
extern void SND_InvalidateBankData(int start, int end);
struct SndBank;
extern void SND_DestroyBank(struct SndBank *bank);

/* The sound heap's callback for a bank file's block that is given up. */
void Snd_DisposeBank(void *memory, int size, int arc, int file) {
    DisposeCallback(memory, arc, file);
    SND_InvalidateBankData((int)memory, (int)memory + size);
    SND_DestroyBank(memory);
}
