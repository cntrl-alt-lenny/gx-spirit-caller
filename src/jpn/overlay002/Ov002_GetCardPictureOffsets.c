#include "../game/ov002_board_selection.h"
#include "../game/ov002_effect_areas.h"
#include "../game/ov002_animation.h"

struct Ov002Animation;
#include "../game/ov002_view.h"
#include "../game/ov002_field.h"

/* The column of the selected card picks one of three pairs of offsets. For a hand card it is the
 * place in the visible part of the hand, modulo 3. For other areas a table gives it. */
int Ov002_GetCardPictureOffsets(struct Ov002Animation *unusedEffects, u32 *pictureOffset, u32 *paletteOffset) {
    Ov002Selection selected;
    int column;
    Ov002BoardEntries *board = &gOv002_BoardView.entries;

    selected.raw = gOv002_BoardView_MarkersBase.cursor.raw;
    if (selected.location.area == HAND) {
        column = (selected.location.index - board->hands[selected.location.player].first) % 3;
    } else {
        column = gOv002_AreaNeighbours[selected.location.area].pictureIndex;
    }
    switch (column) {
    case 0:
    default:
        *pictureOffset = 0x17000;
        *paletteOffset = 0;
        break;
    case 1:
        *pictureOffset = 0x16000;
        *paletteOffset = 0x1500;
        break;
    case 2:
        *pictureOffset = 0x15000;
        *paletteOffset = 0xeb00;
        break;
    }
    return 1;
}
