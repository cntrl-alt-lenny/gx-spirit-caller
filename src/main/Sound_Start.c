extern int Sound_Init(char *name, char *base, int size, int priority, int limit);
extern void VBlank_SetSoundCallback(void (*callback)(void));
extern void Sound_CountVBlank(void);     /* runs on each vertical blank */
extern int Sound_SetCaptureEffect(int id);
extern char gSoundDirectory[];
extern char gSoundWorkMemory[];

void Sound_Start(void) {
    if (Sound_Init(gSoundDirectory, gSoundWorkMemory, 0x80000, 10, 24)) {
        VBlank_SetSoundCallback(Sound_CountVBlank);
    }
    Sound_SetCaptureEffect(1);
}
