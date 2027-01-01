#include "../game/ov002_board_selection.h"
#include "game/ov002_position.h"
#include "../game/ov002_view.h"
struct Ov002BoardEntries;
#include "../game/ov002_buttons.h"

extern void Ov002_GetBoardPosition(Ov002Point *out, struct Ov002BoardEntries *board, int player, int area, int index);

int Ov002_HitTestActionMenu(Ov002ActionMenu *menu, int x, int y) {
    Ov002Selection selection;
    Ov002Point centre, result;
    int top, left, width, delta;

    if (menu->active != 0 && menu->count > 0) {
        selection = gOv002_BoardView_MarkersBase.cursor;
        Ov002_GetBoardPosition(&result, &gOv002_BoardView.entries, selection.location.player,
                selection.location.area, selection.location.index);
        centre = result;
        width = menu->count * 25;
        left = centre.x - width / 2;
        top = centre.y - 38;
        if (y >= top && y < top + 24) {
            delta = x - left;
            if (delta >= 0 && delta < width) {
                return delta / 25 + 1;
            }
        } else if (y >= centre.y - 14 && y < centre.y + 13) {
            if (((unsigned int)selection.raw << 26 >> 27) < 10) {
                if (x >= centre.x - 13 && x < centre.x + 13) {
                    return 0;
                }
            } else {
                if (x >= centre.x - 10 && x < centre.x + 10) {
                    return 0;
                }
            }
        }
    }
    return -1;
}
