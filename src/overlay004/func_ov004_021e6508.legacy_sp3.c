/* func_ov004_021e6508: move one row of the on-screen number pad to a new
 * height while the pad slides in or out. A row holds up to three digit keys,
 * their text sprites and, on the lower rows, the wide keys. */

#include "ov004_wifi.h"

typedef struct ObjBlock ObjBlock;
typedef struct TextCanvas TextCanvas;

typedef struct {
    u8 count[5];
} RowCounts;

extern const RowCounts data_ov004_022092f8;
extern const RowCounts data_ov004_02209300;
extern const RowCounts data_ov004_02209308;
extern const Point data_ov004_02209318[];
extern const Point data_ov004_02209320[];
extern const Point data_ov004_02209350[];

extern void func_ov004_021fe224(ObjBlock *block, int index, int x, int y);
extern void func_ov004_021fe3b8(ObjBlock *block, int index, int effect, int param);
extern void func_ov004_021feddc(TextCanvas *canvas, int x, int y, ObjBlock *block, int priority);

static inline void ShowSprite(Sprite *sprite) {
    sprite->attr01 = sprite->attr01 & 0xc1fffcff;
}

static inline void SetSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e6508(int row, int y) {
    const RowCounts digits = data_ov004_02209300;
    const RowCounts smallKeys = data_ov004_02209308;
    const RowCounts wideKeys = data_ov004_022092f8;
    int key;
    int i;

    for (i = 0, key = row * 3; i < digits.count[row]; i++, key++) {
        ShowSprite(data_ov004_02293b20->digits[key]);
        SetSpritePosition(data_ov004_02293b20->digits[key], data_ov004_02209350[key].x, y);
    }

    if (row < 4) {
        func_ov004_021feddc(data_ov004_02293b20->canvas[row], data_ov004_02209350[row * 3].x, y,
                            data_ov004_02293b20->texts[row], 2);
    }

    for (i = 0; i < smallKeys.count[row]; i++) {
        ShowSprite(data_ov004_02293b20->smallKeys[i]);
        SetSpritePosition(data_ov004_02293b20->smallKeys[i], data_ov004_02209318[i].x, y);
    }

    for (i = 0; i < wideKeys.count[row]; i++) {
        func_ov004_021fe3b8(data_ov004_02293b20->wideKeys[i], -1, 0, 0);
        func_ov004_021fe224(data_ov004_02293b20->wideKeys[i], -1, data_ov004_02209320[i].x, y);
    }
}
