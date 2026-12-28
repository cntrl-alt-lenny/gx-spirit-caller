#include <nitro/snd.h>


extern int SND_AllocCommand(int a); /* returns an address; bit 0 of a: wait until one is free */
extern void SND_PushCommand(SndCommand *command);

/* Puts a command and its arguments at the end of the list to be sent. */
void PushCommand_impl(int command, int a, int b, int c, int d) {
    SndCommand *entry = (SndCommand *)SND_AllocCommand(1);

    if (entry == 0) {
        return;
    }
    entry->command = command;
    entry->args[0] = a;
    entry->args[1] = b;
    entry->args[2] = c;
    entry->args[3] = d;
    SND_PushCommand(entry);
}
