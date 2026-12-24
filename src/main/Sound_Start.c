/* Sound_Start — stack-arg call, guard, then two more calls (clean wrapper). */

extern int  Sound_Init(void *a, void *b, int c, int d, int e);
extern void VBlank_SetSoundCallback(void *fn);
extern void func_020351e8(void);
extern int func_020379f8(int v);
extern int  data_020c3fa0;
extern int  data_02106a58;

void Sound_Start(void)
{
    if (Sound_Init(&data_020c3fa0, &data_02106a58, 0x80000, 0xa, 0x18))
        VBlank_SetSoundCallback((void *)func_020351e8);
    func_020379f8(1);
}
