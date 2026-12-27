extern void Ov002_DrawOpponentWaitIcon(int self);
extern void Ov002_DrawDuelTimers(int board);

void Ov002_DrawBoardTimersAndWaitIcon(int board) {
    Ov002_DrawOpponentWaitIcon(board);
    Ov002_DrawDuelTimers(board);
}
