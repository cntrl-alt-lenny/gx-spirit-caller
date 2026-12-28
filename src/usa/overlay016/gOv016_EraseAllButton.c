#include "../game/pda_screen.h"

/* The rest of the table that begins with gOv016_CodeButtons. */
struct {
    Button eraseAll;
    Button digits[10];
    u16 padding;
} gOv016_EraseAllButton = {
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
