#include "../game/ov005_local.h"

/* One table of ten buttons. It is in two parts only because our symbols.txt has a second label, at
 * BUTTON_RETURN. */
Button gOv005_KeyboardButtons[] = {
    { 101, 172, 50, 15, 2, 1 },     /* BUTTON_TABS */
    { 51, 172, 50, 15, 2, 1 },
    { 151, 172, 50, 15, 2, 1 },
    { 226, 25, 24, 20, 2, 1 },      /* BUTTON_SCROLL */
    { 226, 117, 24, 20, 2, 1 },
};
Button gOv005_KeyboardCommandButtons[] = {
    { 228, 166, 26, 26, 2, 1 },     /* BUTTON_RETURN */
    { 16, 140, 38, 20, 2, 1 },      /* BUTTON_ACTIONS */
    { 58, 140, 38, 20, 2, 1 },
    { 100, 140, 38, 20, 3, 2 },
    { 142, 140, 80, 20, 3, 2 },
};
