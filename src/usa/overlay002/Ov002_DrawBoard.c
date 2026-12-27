extern void Ov002_PrepareCardRotations(void);
extern void Ov002_DrawUnusableZones(void *self);
extern void Ov002_DrawMaterialMarks(void *self);
extern void Ov002_DrawChainLinks(void *self);
extern void Ov002_DrawAttackArrows(void *board);
extern void Ov002_DrawSlotRelations(void *self);
extern void Ov002_DrawAllBoardCards(void *self);
extern void Ov002_DrawBoardCursor(void *self);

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
