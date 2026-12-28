extern int Snd_CountFreeCommands(void);
extern int Snd_CountUnsentCommands(void);

int SND_CountWaitingCommand(void) {
    int a = Snd_CountFreeCommands();
    int b = Snd_CountUnsentCommands();
    return (0x100 - a) - b;
}
