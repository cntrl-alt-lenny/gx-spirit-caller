#include "../game/memory.h"
#include "../game/scene2d.h"
#include "../game/ov002_buttons.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

void Ov002_DrawActionLabel(Ov002ButtonPanel *self) {
    char *buf;
    int i;
    int offset;
    char *cursor;

    if (self->current < 0) {
        return;
    }
    buf = Memory_AllocForGroup(0x300, 4, 0);
    MIi_CpuClearFast(0, buf, 0x300);
    Text_InitArea(&gTextState, 12, 2);
    Text_DrawWithOutline(&gTextState, GameText_Get(self->actions[self->current] + 0x386),
        buf, 1, 2, 12);
    self->labelWidth = gTextState.x;
    DC_FlushRange(buf, 0x300);
    for (i = 0, offset = 0x5c80, cursor = buf; i < 3; offset += 0x100, cursor += 0x80, i++) {
        GXS_LoadOBJ(cursor, offset, 0x80);
        GXS_LoadOBJ(cursor + 0x180, 0x5c80 + (i * 2 + 1) * 0x80, 0x80);
    }
    Memory_FreeBlock(buf);
}
