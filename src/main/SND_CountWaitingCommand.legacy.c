extern int func_02095514(void);
extern int func_020954d4(void);

int SND_CountWaitingCommand(void) {
    int a = func_02095514();
    int b = func_020954d4();
    return (0x100 - a) - b;
}
