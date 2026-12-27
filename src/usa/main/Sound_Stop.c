extern void func_02034b88(int value);    /* last sound call before detaching the callback */
extern void VBlank_SetSoundCallback(void (*callback)(void));

void Sound_Stop(void) {
    func_02034b88(1);
    VBlank_SetSoundCallback(0);
}
