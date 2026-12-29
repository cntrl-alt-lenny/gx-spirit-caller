#include "../game/ov002_markers.h"
#include "../game/ov002_turn.h"
#include "../game/scene2d.h"

enum { STANDARD_PALETTE = 0, EXTENDED_PALETTE = 1 };
enum { NO_PALETTE = -1, NO_TILES = -1 };

extern void Ov002_LoadHandArrows(void);
extern void Ov002_LoadPileSprites(void);
extern void Ov002_InitHandView(Ov002HandView *hand, int player);
extern void Ov002_InitPileView(Ov002PileView *pile, int player, int area);
/* The paths of the files. */
extern char gOv002_CursorPath[], gOv002_AttackIconPath[], gOv002_ChainCirclePath[],
        gOv002_ChainNumberPath[], gOv002_AffectIconPath[], gOv002_BoardSpritePath3400[], gOv002_TimeNumberPath0[],
        gOv002_TimeNumber1Path[];

static inline void loadSprites(char *path, int paletteKind, int tileOffset, int paletteOffset) {
    GraphicsLoadRequest load;
    void *file = File_Load(path, 4, 0);

    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_OBJ;
    if (paletteKind == EXTENDED_PALETTE) {
        load.useExtendedPalette = 1;
    }
    load.tileOffset = tileOffset;
    load.paletteOffset = paletteOffset;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
}

/* Reset the markers and the cursor, load the sprites, and set up the views of both players. */
void Ov002_InitBoardView(Ov002BoardMarkers *board) {
    int player, i;

    board->previewTicks = 0;
    board->tick = 0;
    board->markCount = 0;
    board->shownCount = 0;
    board->markFade = 0;
    board->linkCount = 0;
    board->linkTimer = 0;
    board->cursor.player = (u16)DUEL_INFO.localPlayer;
    board->cursor.area = HAND;
    board->cursor.index = 0;
    board->cursor.visible = 0;
    loadSprites(gOv002_CursorPath, STANDARD_PALETTE, 0, 0);
    loadSprites(gOv002_AttackIconPath, EXTENDED_PALETTE, 0x9480, 0x200);
    loadSprites(gOv002_ChainCirclePath, EXTENDED_PALETTE, 0xa080, NO_PALETTE);
    loadSprites(gOv002_ChainNumberPath, EXTENDED_PALETTE, 0xa480, NO_PALETTE);
    loadSprites(gOv002_AffectIconPath, EXTENDED_PALETTE, 0xb280, NO_PALETTE);
    loadSprites(gOv002_BoardSpritePath3400, STANDARD_PALETTE, 0x3400, 0x80);
    loadSprites(gOv002_TimeNumberPath0, STANDARD_PALETTE, 0x8980, 0x1a0);
    loadSprites(gOv002_TimeNumber1Path, STANDARD_PALETTE, NO_TILES, 0x1c0);
    Ov002_LoadPileSprites();
    Ov002_LoadHandArrows();
    for (player = 0; player < 2; player++) {
        for (i = 0; i < 4; i++) {
            Ov002_InitPileView(&board->entries.piles[player][i], player, i + EXTRA_DECK);
        }
        Ov002_InitHandView(&board->entries.hands[player], player);
    }
}
