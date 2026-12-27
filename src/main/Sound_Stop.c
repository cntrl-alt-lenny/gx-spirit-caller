extern void func_02034bd8(int value);    /* last sound call before detaching the callback */
extern void VBlank_SetSoundCallback(void (*callback)(void));

void Sound_Stop(void) {
    func_02034bd8(1);
    VBlank_SetSoundCallback(0);
}
