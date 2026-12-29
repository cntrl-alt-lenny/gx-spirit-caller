#include "../game/ov002_view.h"

struct Ov002BoardMarkers;
struct Ov002BoardMarkers;
struct Ov002BoardMarkers;
struct Ov002BoardView;
struct Ov002BoardMarkers;
struct Ov002BoardEntries;
struct Ov002BoardMarkers;

void Ov002_DrawBoard(void *board) {
    Ov002_PrepareCardRotations();
    Ov002_DrawUnusableZones(board);
    Ov002_DrawMaterialMarks(board);
    Ov002_DrawChainLinks(board);
    Ov002_DrawAttackArrows(board);
    Ov002_DrawSlotRelations(board);
    Ov002_DrawAllBoardCards(board);
    Ov002_DrawBoardCursor(board);
}
