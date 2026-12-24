/* func_ov002_0229f7e8: load the pictures of the duel cursor for its present state, and keep a copy
 * of the palette they bring.
 *
 * Only the path of icon_cur is a string here. The original keeps its address over a call, which the
 * compiler does for a string of the file itself and not for a variable. The strings of this file
 * would not all lie at multiples of 4, as the five paths do, so the other four stay variables. */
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
    int state;
    char pad8[0x6c];
    u16 palette[16];
} Cursor;

extern char data_ov002_022cbba8[];      /* "/duel2d/phase_cur.LZ5bg" */
extern char data_ov002_022cbbd8[];      /* "/duel2d/btn_cur.LZ5bg" */
extern char data_ov002_022cbbf0[];      /* "/duel2d/btn_cur2.LZ5bg" */
extern char data_ov002_022cbc08[];      /* "/duel2d/cursor.LZ5bg" */

extern int GraphicsLoad_Init(void *picture);
extern int GraphicsLoad_Run(void *picture);
extern void *File_Load(void *path, int align, int flags);
extern void Task_Invoke(void *file);

void func_ov002_0229f7e8(Cursor *cursor) {
    Picture icon, pointer, picture;
    char *path = 0;

    switch (cursor->state) {
    case 4:
        path = data_ov002_022cbba8;
        break;
    case 5:
    case 6:
    case 9:
        path = "/duel2d/icon_cur.LZ5bg";
        GraphicsLoad_Init(&icon);
        icon.file = File_Load(path, 4, 0);
        icon.kind = 9;
        icon.tileOffset = 0xc980;
        icon.paletteOffset = -1;
        GraphicsLoad_Run(&icon);
        Task_Invoke(icon.file);
        path = data_ov002_022cbbd8;
        break;
    case 7:
        path = data_ov002_022cbbf0;
        break;
    case 11:
    case 12:
    case 32:
        break;
    default:
        path = data_ov002_022cbbd8;
        break;
    }

    if (cursor->state < 0) {
        GraphicsLoad_Init(&pointer);
        pointer.file = File_Load(data_ov002_022cbc08, 4, 0);
        pointer.kind = 9;
        pointer.tileOffset = -1;
        pointer.paletteOffset = 0x160;
        GraphicsLoad_Run(&pointer);
        Task_Invoke(pointer.file);
    }

    if (path == 0) return;
    GraphicsLoad_Init(&picture);
    picture.file = File_Load(path, 4, 0);
    picture.kind = 9;
    picture.tileOffset = 0xb980;
    picture.paletteOffset = 0x140;
    GraphicsLoad_Run(&picture);
    Task_Invoke(picture.file);
    MIi_CpuCopyFast((void *)0x05000740, cursor->palette, sizeof(cursor->palette));
}
