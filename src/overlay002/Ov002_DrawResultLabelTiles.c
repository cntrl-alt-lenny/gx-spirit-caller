#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);
extern void Text_InitArea(void *text, int width, int height);
extern void Text_DrawWithOutline(void *text, char *string, void *tiles, int x, int e, int size);
extern char gTextState[];

int Ov002_DrawResultLabelTiles(char *text, char *tileOffset, int size) {
    void *task;
    int topBytes;
    int i;
    char *destination;
    char *source;
    int bottomBytes;

    task = Task_PostLocked(0x400, 4, 0);
    Text_InitArea(gTextState, 0x10, 2);
    MIi_CpuClearFast(0, task, 0x400);
    Text_DrawWithOutline(gTextState, text, task, 1, 2, size);
    DC_FlushRange(task, 0x400);
    topBytes = 0x80;
    i = 0;
    destination = tileOffset;
    source = (char *)task;
    bottomBytes = topBytes;
    for (; i < 4; i++) {
        GXS_LoadOBJ((int)source, (int)destination, topBytes);
        GXS_LoadOBJ((int)(source + 0x200), (int)(tileOffset + (i * 2 + 1) * 0x80), bottomBytes);
        destination += 0x100;
        source += 0x80;
    }
    Task_InvokeLocked(task);
    return *(int *)(gTextState + 8);
}
