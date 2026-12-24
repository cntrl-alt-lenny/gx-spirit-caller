#include "ov004_wifi.h"

typedef struct {
    u8 count[5];
} RowCounts;

extern const RowCounts gOv004_KeyboardRowKeys;
extern const RowCounts gOv004_KeyboardRowFunctionKeys;
extern const RowCounts gOv004_KeyboardRowButtons;

void Ov004_PlaceKeyboardRow(int page, int row, int y) {
    const RowCounts keys = gOv004_KeyboardRowKeys;
    const RowCounts markers = gOv004_KeyboardRowFunctionKeys;
    const RowCounts buttons = gOv004_KeyboardRowButtons;
    int index;
    int marker;
    int i;

    for (i = 0, index = row * 12; i < keys.count[row]; i++, index++) {
        UiOam_Show(gOv004_Keyboard->keys[index]);
        UiOam_SetPosition(gOv004_Keyboard->keys[index], gOv004_KeyCorners[index].x, y);
    }

    if (row < 4) {
        Ov004_ArrangeCanvasSprite(gOv004_Keyboard->canvases[page][row],
                                  gOv004_KeyCorners[row * 12].x, y, gOv004_Keyboard->rows[row], 2);
    }

    marker = FX_ModS32(row + 3, 4);
    for (i = 0; i < markers.count[row]; i++) {
        UiOam_Show(gOv004_Keyboard->functionKeys[marker]);
        UiOam_SetPosition(gOv004_Keyboard->functionKeys[marker],
                          gOv004_FunctionKeyCorners[marker].x, y);
    }

    for (i = 0; i < buttons.count[row]; i++) {
        Ov004_SetSpriteEffect(gOv004_Keyboard->buttons[i], UI_WHOLE_SPRITE, 0, 0);
        Ov004_SetSpritePosition(gOv004_Keyboard->buttons[i], UI_WHOLE_SPRITE,
                                gOv004_KeyboardButtonCorners[i].x, y);
    }
}
