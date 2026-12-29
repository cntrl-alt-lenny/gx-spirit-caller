#include "../../game/ov016_core.h"

/* The code indexes from Back across Left, Right, OK and Erase All.
 * Equal-sized buttons are emitted in reverse order. */
Button gOv016_OkButton = { 172, 89, 49, 62, 2, 0 };
Button gOv016_RightButton = { 127, 123, 39, 28, 2, 0 };
Button gOv016_LeftButton = { 82, 123, 39, 28, 2, 0 };
Button gOv016_CodeButtons[] = { { 228, 165, 26, 26, 2, 0 } };

/* The rest of the table that begins with gOv016_CodeButtons. */
CodeButtonTail gOv016_EraseAllButton = {
    { 172, 55, 49, 28, 2, 0 },
    {
        { 37, 123, 39, 28, 2, 0 },
        { 37, 21, 39, 28, 2, 0 },
        { 82, 21, 39, 28, 2, 0 },
        { 127, 21, 39, 28, 2, 0 },
        { 37, 55, 39, 28, 2, 0 },
        { 82, 55, 39, 28, 2, 0 },
        { 127, 55, 39, 28, 2, 0 },
        { 37, 89, 39, 28, 2, 0 },
        { 82, 89, 39, 28, 2, 0 },
        { 127, 89, 39, 28, 2, 0 },
    },
    0,
};
