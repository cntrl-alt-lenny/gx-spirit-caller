#include "../game/sound_commands.h"
#include "../game/sound_files.h"

struct SndBank;

/* The sound heap's callback for a bank file's block that is given up. */
void Snd_DisposeBank(void *memory, int size, int arc, int file) {
    DisposeCallback(memory, arc, file);
    SND_InvalidateBankData((int)memory, (int)memory + size);
    SND_DestroyBank(memory);
}
