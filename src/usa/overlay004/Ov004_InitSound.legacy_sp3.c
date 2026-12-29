#include "ov004_wifi.h"

extern char gOv004_PathSoundDataSdat[];

extern void NNS_SndInit(void);
extern void NNS_SndArcInitOnMemory(SndArc *archive, char *base);
struct SndHeap;
extern int NNS_SndArcPlayerSetup(struct SndHeap *heap);
/* Clears the sound handle. */
extern void Snd_ClearHandle(SndHandle *handle);

void Ov004_InitSound(void) {
    u32 size;

    gOv004_Sound = Ov004_AllocMemory(sizeof(SoundWork), 4);
    gOv004_Sound->data = Ov004_LoadFile(gOv004_PathSoundDataSdat, &size, 0x20);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(&gOv004_Sound->archive, gOv004_Sound->data);
    NNS_SndArcPlayerSetup(0);
    Snd_ClearHandle(&gOv004_Sound->handle);
    gOv004_Sound->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateSound, 0, 200);
}
