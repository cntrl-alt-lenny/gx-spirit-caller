extern void Ov002_PrepareCardRotations(void);
struct Ov002BoardMarkers;
extern void Ov002_DrawUnusableZones(struct Ov002BoardMarkers *self);
struct Ov002BoardMarkers;
extern void Ov002_DrawMaterialMarks(struct Ov002BoardMarkers *self);
struct Ov002BoardMarkers;
extern void Ov002_DrawChainLinks(struct Ov002BoardMarkers *self);
struct Ov002BoardView;
extern void Ov002_DrawAttackArrows(struct Ov002BoardView *board);
struct Ov002BoardMarkers;
extern void Ov002_DrawSlotRelations(struct Ov002BoardMarkers *self);
struct Ov002BoardEntries;
extern void Ov002_DrawAllBoardCards(struct Ov002BoardEntries *entries);
struct Ov002BoardMarkers;
extern void Ov002_DrawBoardCursor(struct Ov002BoardMarkers *self);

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
