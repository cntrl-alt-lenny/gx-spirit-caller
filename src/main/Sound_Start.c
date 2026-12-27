extern int Sound_Init(void *name, void *base, int size, int priority, int limit);
extern void VBlank_SetSoundCallback(void (*callback)(void));
extern void func_020351e8(void);     /* runs on each vertical blank */
extern int func_020379f8(int id);
extern int data_020c3fa0;
extern int data_02106a58;

void Sound_Start(void) {
    if (Sound_Init(&data_020c3fa0, &data_02106a58, 0x80000, 10, 24)) {
        VBlank_SetSoundCallback(func_020351e8);
    }
    func_020379f8(1);
}
