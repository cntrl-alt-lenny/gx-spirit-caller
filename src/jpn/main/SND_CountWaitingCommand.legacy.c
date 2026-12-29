#include "../game/sound_commands.h"

int SND_CountWaitingCommand(void) {
    int a = Snd_CountFreeCommands();
    int b = Snd_CountUnsentCommands();
    return (0x100 - a) - b;
}
