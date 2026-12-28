extern void Sound_RequestShutdown(int value);    /* last sound call before detaching the callback */
extern void VBlank_SetSoundCallback(void (*callback)(void));

void Sound_Stop(void) {
    Sound_RequestShutdown(1);
    VBlank_SetSoundCallback(0);
}
