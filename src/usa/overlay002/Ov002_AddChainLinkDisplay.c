#include "../game/ov002_markers.h"
#include "../game/scene2d.h"

extern char gOv002_ChainLinkGraphicsPath[];

/* Mark the card of chain link linkNumber on the board. Ignored unless it is the next link. */
void Ov002_AddChainLinkDisplay(Ov002BoardMarkers *self, int player, int area, int linkNumber) {
    GraphicsLoadRequest load;
    Ov002BoardLocation location;

    void *file;
    int linkCount = self->linkCount;
    if (linkNumber - 1 != linkCount) {
        return;
    }
    location.player = player;
    location.area = area;
    location.index = 0;
    location.faceUp = 0;
    location.battlePosition = 0;
    self->links[self->linkCount++] = location;
    self->linkTimer = LINK_TICKS;
    file = File_Load(gOv002_ChainLinkGraphicsPath, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0xb980;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
    PLAY_SOUND(0x36);
}
