#include "../game/save.h"
#include "../game/ov002_buttons.h"
#include "../game/card_text.h"
#include "../game/ov002_field_selection.h"

int Ov002_HitTestBoardButtons(Ov002ActionMenu *menu, int x, int y) {
    int position, left, top;

    if (menu->active != 0) {
        position = gSave.duelLayout;
        left = position % 2 ? 231 : 0;
        top = 171 - (position / 2) * 16;
        if (x >= left && x < left + 25 && y >= top && y < top + 21) {
            return 0;
        }
        if (Ov002_CanCancelFieldSelection(0) != 0) {
            if (x >= left && x < left + 25 && y >= top - 21 && y < top) {
                return 4;
            }
        }
        if (CardText_HasMore() != 0) {
            position = gSave.duelLayout;
            top = 16 - (position / 2) * 16;
            if (x >= 231 && x < 256 && y >= top && y < top + 21) {
                return 1;
            }
        }
    } else {
        position = gSave.duelLayout;
        left = position % 2 ? 231 : 0;
        top = 171 - (position / 2) * 16;
        if (x >= left && x < left + 25) {
            if (y >= top && y < top + 21) {
                return 2;
            }
            if (y >= top - 21 && y < top) {
                return 3;
            }
        }
    }
    return -1;
}
