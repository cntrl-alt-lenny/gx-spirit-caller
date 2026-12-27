extern int func_02095420(void);
extern int func_020953e0(void);

int SND_CountWaitingCommand(void) {
    int a = func_02095420();
    int b = func_020953e0();
    return (0x100 - a) - b;
}
