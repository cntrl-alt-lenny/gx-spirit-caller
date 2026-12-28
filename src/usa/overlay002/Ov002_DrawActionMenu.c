#include "../game/scene2d.h"
#include "../game/ov002_buttons.h"

typedef struct { int x, y; } Point;

#define ATTR01_POSITION_MASK (ATTR01_X(-1) | ATTR01_Y(-1))
#define ATTR01_SHAPE_MASK 0xc000c000
#define ATTR01_AFFINE 0x100
#define ATTR01_AFFINE_NUMBER(n) ((n) << 25)
#define ATTR2_TILE_MASK 0x3ff
#define BOARD_LAYOUT ((int)gSave.duelLayout)

/* The buttons at the edge of the screen, as in Ov002_HitTestBoardButtons. A and B are there while
 * there is no choice, and belong to the keys. */
enum { EDGE_CARD_TEXT, EDGE_NEXT_PAGE, EDGE_KEY_A, EDGE_KEY_B, EDGE_CANCEL };

/* Places in sprite memory; a tile number counts steps of 128 bytes. A pressed button is the second
 * picture of its pair. */
enum {
    ACTION_ICONS = 0x3b00, BUTTON_CURSOR = 0x5880, LABEL_PICTURE = 0x5c80, EDGE_PICTURES = 0x5f80,
    PRESSED_STEP = 0x400, EDGE_STEP = 2 * PRESSED_STEP
};
enum { ICON_WIDTH = 12, BUTTON_WIDTH = 25, SCREEN_WIDTH = 256 };

extern char gOv002_BoardOamManager[];
extern Ov002BoardView gOv002_BoardView;
/* A label 0x500 bytes into gOv002_BoardView; the original reads the board's cursor through it. */
extern struct { char pad0[0x90]; Ov002Selection cursor; } data_ov002_022d1830;
extern int CardText_HasMore(void);
extern void MTX_SetScale22_(int *matrix, int a, int b);
extern void Ov002_GetBoardPosition(Point *out, Ov002BoardEntries *board, int player, int area,
        int index);
extern int Ov002_CanCancelFieldSelection(int allowForKindsTwoAndThree);
extern int Ov002_AcquireActionButtonTiles(Ov002ButtonPanel *menu, int action);
extern void Ov002_DrawActionLabel(Ov002ButtonPanel *self);

static inline void SetPosition(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & ~ATTR01_POSITION_MASK) | ATTR01_Y(y) | ATTR01_X(x);
}

static inline void SetTile(Sprite *sprite, int tile) {
    sprite->attr2 = (sprite->attr2 & ~ATTR2_TILE_MASK) | tile;
}

/* While a choice is open, draws the actions for the card under the cursor: small icons, or once the
 * card is touched the buttons, which grow at first, with the cursor and the name of the current
 * one. Then come the buttons at the edge of the screen. */
void Ov002_DrawActionMenu(Ov002ButtonPanel *menu) {
    int i;
    int layout;
    int edgeX, edgeY;
    Ov002BoardLocation location;
    Sprite sprite;
    Point card, position;
    int matrix[4];

    for (i = 0; i < ACTION_BUTTONS; i++) {
        menu->ages[i]++;
    }
    layout = BOARD_LAYOUT;
    edgeX = layout % 2 ? 231 : 0;
    if (menu->active) {
        location = data_ov002_022d1830.cursor.location;
        Ov002_GetBoardPosition(&position, &gOv002_BoardView.entries, location.player, location.area,
                location.index);
        card = position;
        sprite.attr01 = ATTR01_16X16;
        sprite.attr2 = ATTR2_PALETTE(6);
        if (gOv002_DuelScene.inputState != 1) {
            int j;

            for (j = 0; j < menu->count; j++) {
                SetPosition(&sprite, card.x - menu->count * ICON_WIDTH / 2 + j * ICON_WIDTH,
                        card.y - 26);
                SetTile(&sprite, ((menu->actions[j] << 7) + ACTION_ICONS) / 128);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
            }
        } else {
            int scale, affine, width, y, adjust;

            scale = FX(9) / (9 - menu->opening);
            MTX_SetScale22_(matrix, scale, scale);
            affine = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, matrix);
            width = FX(BUTTON_WIDTH) / scale;
            adjust = -(33 - width) / 2;
            y = card.y - 14 - width - (32 - width) / 2;
            if (menu->changed == 1) {
                Ov002_DrawActionLabel(menu);
            }
            sprite.attr01 = (sprite.attr01 & ~ATTR01_SHAPE_MASK) | ATTR01_32X32;
            if ((!Touch_IsHeld() || menu->pressed != 0) && menu->current >= 0 &&
                    menu->opening == 0) {
                int x = card.x - menu->count * BUTTON_WIDTH / 2 + menu->current * BUTTON_WIDTH +
                        adjust;
                int frame;

                SetPosition(&sprite, x, y);
                if (gSharedState.frame & 16) {
                    frame = 0;
                } else {
                    frame = 1;
                }
                SetTile(&sprite, (BUTTON_CURSOR + (frame << 9)) / 128);
                sprite.attr01 &= ~ATTR01_MODE_MASK;
                sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(1);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
                if (y - 12 >= 0 && menu->changed == 0) {
                    int x = card.x - menu->count * BUTTON_WIDTH / 2 +
                            menu->current * BUTTON_WIDTH + 12;

                    if (x - menu->labelWidth / 2 < 0) {
                        x = menu->labelWidth / 2;
                    }
                    if (x + menu->labelWidth / 2 >= SCREEN_WIDTH) {
                        x = SCREEN_WIDTH - menu->labelWidth / 2;
                    }
                    sprite.attr01 = (sprite.attr01 & ~ATTR01_SHAPE_MASK) | ATTR01_32X16;
                    sprite.attr01 &= ~ATTR01_256_COLOURS;
                    sprite.attr01 &= ~ATTR01_MODE_MASK;
                    sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(7);
                    for (i = 0; i < 3; i++) {
                        SetPosition(&sprite, x - menu->labelWidth / 2 + i * 32, y - 12);
                        SetTile(&sprite, (LABEL_PICTURE + (i << 8)) / 128);
                        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
                    }
                }
            }
            sprite.attr01 = (sprite.attr01 & ~ATTR01_SHAPE_MASK) | ATTR01_32X32;
            sprite.attr01 |= ATTR01_256_COLOURS;
            sprite.attr01 &= ~ATTR01_MODE_MASK;
            sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(2);
            sprite.attr01 = (sprite.attr01 & ~ATTR01_CORNER_MASK) | ATTR01_AFFINE |
                    ATTR01_AFFINE_NUMBER(affine);
            for (i = 0; i < menu->count; i++) {
                int pressedPicture = 0;

                if (menu->current == i && (menu->pressed || menu->timer)) {
                    pressedPicture = 1 - (menu->timer / 2) % 2;
                }
                SetPosition(&sprite, card.x - width * menu->count / 2 + i * width + adjust, y);
                SetTile(&sprite, (Ov002_AcquireActionButtonTiles(menu, menu->actions[i]) +
                        (pressedPicture << 10)) / 128);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
            }
            sprite.attr01 &= ~ATTR01_CORNER_MASK;
            if (menu->opening) {
                menu->opening--;
            }
            if (menu->changed) {
                menu->changed--;
            }
        }
        {
            int selected;

            sprite.attr01 = (sprite.attr01 & ~ATTR01_SHAPE_MASK) | ATTR01_32X32;
            sprite.attr01 |= ATTR01_256_COLOURS;
            sprite.attr01 &= ~ATTR01_MODE_MASK;
            sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(2);
            sprite.attr2 = (sprite.attr2 & ~ATTR2_PRIORITY(3)) | ATTR2_PRIORITY(1);
            edgeY = 171 - ((BOARD_LAYOUT / 2) << 4);
            SetPosition(&sprite, edgeX, edgeY);
            selected = menu->hover == EDGE_CARD_TEXT && menu->pressed != 0;
            selected |= gOv002_DuelScene.cardText;
            SetTile(&sprite, (selected * PRESSED_STEP + EDGE_PICTURES) / 128);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
            if (Ov002_CanCancelFieldSelection(0)) {
                SetPosition(&sprite, edgeX, edgeY - 21);
                SetTile(&sprite, ((menu->hover == EDGE_CANCEL && menu->pressed != 0) *
                        PRESSED_STEP + (EDGE_PICTURES + EDGE_CANCEL * EDGE_STEP)) / 128);
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
            }
            if (!CardText_HasMore()) {
                return;
            }
            SetPosition(&sprite, 231, 16 - ((BOARD_LAYOUT / 2) << 4));
            SetTile(&sprite, ((menu->hover == EDGE_NEXT_PAGE && menu->pressed != 0) *
                    PRESSED_STEP + (EDGE_PICTURES + EDGE_NEXT_PAGE * EDGE_STEP)) / 128);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        }
    } else {
        edgeY = 171 - ((layout / 2) << 4);
        sprite.attr01 = ATTR01_32X32 | ATTR01_256_COLOURS;
        sprite.attr2 = ATTR2_PALETTE(2) | ATTR2_PRIORITY(1);
        SetPosition(&sprite, edgeX, edgeY);
        SetTile(&sprite, ((menu->hover == EDGE_KEY_A) * PRESSED_STEP +
                (EDGE_PICTURES + EDGE_KEY_A * EDGE_STEP)) / 128);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        SetPosition(&sprite, edgeX, edgeY - 21);
        SetTile(&sprite, ((menu->hover == EDGE_KEY_B) * PRESSED_STEP +
                (EDGE_PICTURES + EDGE_KEY_B * EDGE_STEP)) / 128);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
    }
}
