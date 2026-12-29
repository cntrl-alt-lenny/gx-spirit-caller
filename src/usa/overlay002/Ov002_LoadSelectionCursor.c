struct Ov002BoardView;
#include "../game/scene2d.h"
#include "../game/ov002_view.h"

enum { MARKER_PICTURE = 0xb980 };           /* as in Ov002_DrawBoardCursor.c */

extern char gOv002_DrawIconPath[];
extern char gOv002_SelectionCursorPath[];
extern int Ov002_IsKind1SelectionActive(unsigned short *active);

/* Loads the picture that marks what can be picked: the draw icon when a card has to be drawn, or
 * the cursor for cards and zones. Only the cursor brings its palette. */
void Ov002_LoadSelectionCursor(struct Ov002BoardView *unused0) {
    GraphicsLoadRequest load;
    void *file;

    GraphicsLoad_Init(&load);
    if (Ov002_IsKind1SelectionActive(&gOv002_ActionMenu.active) != 0) {
        file = File_Load(gOv002_DrawIconPath, 4, 0);
        load.paletteOffset = -1;
    } else {
        file = File_Load(gOv002_SelectionCursorPath, 4, 0);
        load.paletteOffset = 3 * PALETTE_SIZE;
    }
    load.file = file;
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = MARKER_PICTURE;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
}
