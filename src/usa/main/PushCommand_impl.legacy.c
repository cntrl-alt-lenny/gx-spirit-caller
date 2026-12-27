extern void *SND_AllocCommand(int a);
extern void SND_PushCommand(void *command);

void PushCommand_impl(void *command, void *param0, void *param1, void *param2, void *param3) {
    void *p = SND_AllocCommand(1);
    if (p == 0) {
        return;
    }
    *(void **)((char *)p + 0x4) = command;
    *(void **)((char *)p + 0x8) = param0;
    *(void **)((char *)p + 0xc) = param1;
    *(void **)((char *)p + 0x10) = param2;
    *(void **)((char *)p + 0x14) = param3;
    SND_PushCommand(p);
}
