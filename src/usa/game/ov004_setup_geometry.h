/* Wi-Fi settings touch areas and sprites. */
#ifndef GAME_OV004_SETUP_GEOMETRY_H_
#define GAME_OV004_SETUP_GEOMETRY_H_

#include "game/types.h"

/* A corner, or the width and height of something. */
typedef struct {
    u16 x;
    u16 y;
} UiPoint;

/* Stylus tests include both limits. The whole screen uses (0, 0) to (256, 192). */
typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} UiRect;

/* Corner and size. */
typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} UiArea;

/* One member of a table of points or rectangles: entry i is [i][0]. For tables
 * whose members dsd gave symbols of their own: the table's name and an offset
 * link to the same bytes, but tools/check_references.py accepts only the
 * symbol the original names, unless the table is a proven object. */
typedef u16 UiPointColumn[2];
typedef u16 UiRectColumn[4];

/* One hardware sprite entry. */
typedef struct {
    u32 attr01;
    union {
        u16 attr2;
        struct {
            u16 charNo : 10;
            u16 priority : 2;
            u16 palette : 4;
        };
    };
    u16 affine;
} UiOam;

extern int G2d_ArrangeSpriteTiles(UiOam *oam, int width, int height, int x, int y, int is256Color,
                                  int tile, int boundary);

extern const UiPoint gOv004_ConnectionSpritePositions[6];
extern const UiPoint gOv004_AddressEntryCellSize;
/* the buttons around the list */
extern const UiRect gOv004_SlotSettingsButtons[3];
extern const UiPoint gOv004_NumberPadKeySize;
extern const UiPoint gOv004_NumberPadSmallKeySize;
extern const UiPoint gOv004_NumberPadButtonSize;
extern const UiPoint gOv004_NumberPadSmallKeyCorners[2];
extern const UiPoint gOv004_NumberPadButtonCorners[2];
/* Corners of the digits: three in each row, one in the last. */
extern const UiPoint gOv004_NumberPadKeyCorners[10];
/* size of a row's canvas */
extern const UiPoint gOv004_KeyRowSize;
extern const UiRect gOv004_MoveConsoleNameBox;
extern const UiPoint gOv004_NumberPadRowSize;
extern const UiArea gOv004_TopMessageBox;
extern UiOam *gOv004_OptionsMenuPicture;
extern const UiRect gOv004_OptionsMenuButtons[3];
extern const UiRect gOv004_AccessPointButtons[5];
extern const UiRect gOv004_ConnectionMenuButtons[7];
extern const UiPoint gOv004_SetupDialogTextOffset;
extern const UiRect gOv004_SetupDialogSecondWindow;
/* where the MAC address goes */
extern const UiArea gOv004_MacAddressArea;
/* where the identity goes */
extern const UiArea gOv004_WifiIdArea;
extern const UiRect gOv004_SlotMenuButtons[2][4];
extern const UiRect gOv004_TopMenuButtons[2];

#endif
