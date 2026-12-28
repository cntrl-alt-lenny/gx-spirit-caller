#include "../game/ov002_view.h"
struct Ov002BoardEntries;
#include "../game/ov002_buttons.h"

typedef struct { int x, y; } Point;

extern struct { char pad[0x90]; Ov002Selection selection; } data_ov002_022d1830;
extern Ov002BoardView gOv002_BoardView;
extern void Ov002_GetBoardPosition(Point *out, struct Ov002BoardEntries *board, int player, int area, int index);

int Ov002_HitTestActionMenu(Ov002ActionMenu *menu, int x, int y) {
    Ov002Selection selection;
    Point centre, result;
    int top, left, width, delta;

    if (menu->active != 0 && menu->count > 0) {
        selection = data_ov002_022d1830.selection;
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
