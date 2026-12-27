#include "../game/ov002_board.h"

typedef struct {
    char pad0[0x578];
    int previewTicks;
    char pad1[0x590 - 0x57c];
    Ov002BoardLocation preview;
} Board;

extern void Ov002_SetCardTextView(int showText);

void Ov002_ShowBoardCardBriefly(Board *board, int player, int area, int index) {
    Ov002BoardLocation location;

    location.player = player;
    location.area = area;
    location.index = index;
    location.faceUp = 1;
    location.battlePosition = 0;
    board->preview = location;
    board->previewTicks = 0x60;
    Ov002_SetCardTextView(1);
}
