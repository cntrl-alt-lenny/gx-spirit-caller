#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern void Memory_FreeBlock(void *block);
#include "../game/scene2d.h"

extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

/* Draws a label into a buffer, copies its two tile rows of four blocks into the sub engine's
 * object tiles, and returns the word at gTextState + 8. */
int Ov002_DrawResultLabelTiles(char *text, unsigned int tileOffset, int size) {
    void *buffer;
    int topBytes;
    int i;
    unsigned int destination;
    char *source;
    int bottomBytes;

    buffer = Memory_AllocForGroup(0x400, 4, 0);
    Text_InitArea(&gTextState, 16, 2);
    MIi_CpuClearFast(0, buffer, 0x400);
    Text_DrawWithOutline(&gTextState, text, buffer, 1, 2, size);
    DC_FlushRange(buffer, 0x400);
    topBytes = 0x80;
    i = 0;
    destination = tileOffset;
    source = (char *)buffer;
    bottomBytes = topBytes;
    for (; i < 4; i++) {
        GXS_LoadOBJ(source, destination, topBytes);
        GXS_LoadOBJ(source + 0x200, tileOffset + (i * 2 + 1) * 0x80, bottomBytes);
        destination += 0x100;
        source += 0x80;
    }
    Memory_FreeBlock(buffer);
    return gTextState.x;
}
