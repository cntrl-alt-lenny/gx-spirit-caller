#include "../game/ov002_dialog.h"
#include "../game/scene2d.h"

enum { FRAME_TILES = 0xc440, LINE_BYTES = 32 * 2 };

extern char gOv002_ReplyFramePath[];
extern char gOv002_ReplyFrameSpritesPath[];

/* Loads the tiles and the rows of the frame, and a second file for the sprites. Then draws the
 * frame from self->row + 2: a top line, the given number of middle lines and a bottom line. */
void Ov002_DrawReplyFrame(Ov002Dialog *self, int lines) {
    int i;
    int top;
    int offset;
    char *line;
    GraphicsLoadRequest load;

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_ReplyFramePath, 4, 0);
    load.map = (int)self->work;
    offset = FRAME_TILES;
    load.tileOffset = offset;
    load.layer = LAYER_DB_BG3;
    load.extendedSlot = 7;
    load.paletteOffset = 0x600;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_ReplyFrameSpritesPath, 4, 0);
    load.layer = LAYER_DB_OBJ;
    offset += 0x540;
    load.tileOffset = offset;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    top = self->row + 2;
    MIi_CpuCopyFast(self->frameRows[0], (char *)G2S_GetBG3ScrPtr() + top * LINE_BYTES, LINE_BYTES);
    for (i = 0; i < lines; i++) {
        line = (char *)G2S_GetBG3ScrPtr() + (top + 1 + i) * LINE_BYTES;
        MIi_CpuCopyFast(self->frameRows[1], line, LINE_BYTES);
    }
    line = (char *)G2S_GetBG3ScrPtr() + (top + 1 + i) * LINE_BYTES;
    MIi_CpuCopyFast(self->frameRows[2], line, LINE_BYTES);
}
