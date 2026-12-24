/* Sound_Start — stack-arg call, guard, then two more calls (clean wrapper). */

extern int  Sound_Init(void *a, void *b, int c, int d, int e);
extern void VBlank_SetSoundCallback(void *fn);
extern void func_02035198(void);
extern int func_020379a8(int v);
extern int  data_020c3ec0;
extern int  data_02106978;

void Sound_Start(void)
{
    if (Sound_Init(&data_020c3ec0, &data_02106978, 0x80000, 0xa, 0x18))
        VBlank_SetSoundCallback((void *)func_02035198);
    func_020379a8(1);
}
