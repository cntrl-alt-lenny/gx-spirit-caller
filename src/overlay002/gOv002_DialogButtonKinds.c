/* gOv002_DialogButtonKinds: the palette and the name of each kind of button; Ov002_DrawDialogButton reads the
 * palette. The last word has no name behind it: what it is for is not known. */
#include "game/ov002_dialog.h"

extern char gOv002_DialogButtonNameOk[];    /* "_ok" */
extern char gOv002_DialogButtonNameNo[];    /* "#_no" */
extern char gOv002_DialogButtonYesName[];    /* "#_yes" */
extern char gOv002_ButtonNameOk2[];    /* "_ok_2" */
extern char gOv002_DialogButtonNameLeft[];    /* "_left" */
extern char gOv002_DialogButtonBackName[];    /* "_back" */
extern char gOv002_DialogButtonNameRight[];    /* "_right" */
extern char gOv002_DialogButtonName_Space[];    /* "_space" */
extern char gOv002_DialogButtonName8[];    /* "_result" */
extern char gOv002_DialogButtonNameDecide[];    /* "_decide" */
extern char gOv002_ButtonNameCoin0[];    /* "#_coin0" */
extern char gOv002_DialogButtonNameCoin1[];    /* "#_coin1" */

const Ov002ButtonKinds gOv002_DialogButtonKinds = {
    {
        { 3, gOv002_DialogButtonBackName },
        { 3, gOv002_DialogButtonYesName },
        { 3, gOv002_DialogButtonYesName },
        { 3, gOv002_DialogButtonNameNo },
        { 3, gOv002_DialogButtonNameNo },
        { 3, gOv002_DialogButtonName_Space },
        { 3, gOv002_ButtonNameCoin0 },
        { 3, gOv002_DialogButtonNameCoin1 },
        { 3, gOv002_DialogButtonName8 },
        { 5, gOv002_DialogButtonNameOk },
        { 3, gOv002_ButtonNameOk2 },
        { 3, gOv002_DialogButtonBackName },
        { 3, gOv002_DialogButtonBackName },
        { 3, gOv002_DialogButtonNameDecide },
        { 3, 0 },
        { 3, gOv002_DialogButtonNameLeft },
        { 3, gOv002_DialogButtonNameRight },
    },
    3,
};
