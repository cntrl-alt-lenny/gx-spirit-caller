#include "game/ov002_dialog.h"
#include "game/types.h"
#include <nitro/mi.h>

typedef struct {
    void *file;
    int pad4[2];
    int tileOffset;         /* -1: leave the tiles out */
    short paletteOffset;    /* -1: leave the palette out */
    u16 pad12;
    u16 kind : 4;
    u16 : 12;
    u16 pad16;
    int pad18[4];
} Picture;

typedef struct {
    int pad0;
    int mode;
    char pad8[0x6c];
    u16 palette[16];
} Cursor;

extern char data_ov002_022cbab4[];      /* "/duel2d/phase_cur.LZ5bg" */
extern char data_ov002_022cbae4[];      /* "/duel2d/btn_cur.LZ5bg" */
extern char data_ov002_022cbafc[];      /* "/duel2d/btn_cur2.LZ5bg" */
extern char data_ov002_022cbb14[];      /* "/duel2d/cursor.LZ5bg" */

extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);

/* Only the icon path is stored here. The other four paths have their own labels. */
void Ov002_LoadDialogCursor(Cursor *cursor) {
    Picture icon, pointer, picture;
    char *path = 0;

    switch (cursor->mode) {
    case PROMPT_PHASE:
        path = data_ov002_022cbab4;
        break;
    case PROMPT_TYPE:
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
        path = "/duel2d/icon_cur.LZ5bg";
        GraphicsLoad_Init(&icon);
        icon.file = File_Load(path, 4, 0);
        icon.kind = 9;
        icon.tileOffset = 0xc980;
        icon.paletteOffset = -1;
        GraphicsLoad_Run(&icon);
        Task_Invoke(icon.file);
        path = data_ov002_022cbae4;
        break;
    case PROMPT_POSITION:
        path = data_ov002_022cbafc;
        break;
    case PROMPT_RESULT:
    case PROMPT_HAND:
    case PROMPT_REMAINING_LEVEL:
        break;
    default:
        path = data_ov002_022cbae4;
        break;
    }
    if (cursor->mode < 0) {
        GraphicsLoad_Init(&pointer);
        pointer.file = File_Load(data_ov002_022cbb14, 4, 0);
        pointer.kind = 9;
        pointer.tileOffset = -1;
        pointer.paletteOffset = 0x160;
        GraphicsLoad_Run(&pointer);
        Task_Invoke(pointer.file);
    }
    if (path == 0) {
        return;
    }
    GraphicsLoad_Init(&picture);
    picture.file = File_Load(path, 4, 0);
    picture.kind = 9;
    picture.tileOffset = 0xb980;
    picture.paletteOffset = 0x140;
    GraphicsLoad_Run(&picture);
    Task_Invoke(picture.file);
    MIi_CpuCopyFast((void *)0x05000740, cursor->palette, sizeof(cursor->palette));
}
