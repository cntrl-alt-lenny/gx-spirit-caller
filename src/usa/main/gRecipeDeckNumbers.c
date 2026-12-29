#include "../game/story_tables.h"

const unsigned short gRecipeDeckNumbers[33] = {
    0x0000, 0x0007, 0x000b, 0x000f, 0x0014, 0x001b, 0x0024, 0x0027,
    0x0029, 0x002b, 0x002d, 0x002f, 0x0033, 0x0036, 0x003d, 0x0041,
    0x0043, 0x0045, 0x0047, 0x0049, 0x004c, 0x004e, 0x0058, 0x005b,
    0x005e, 0x0066, 0x0068, 0x0071, 0x0074, 0x0077, 0x007a, 0x007d,
    0x0080,
};

/* Recipe_GetNumberOfPerson looks up one recipe number per person. */
const unsigned short gRecipeNumberByPerson[87] = {
    0, 1, 2, 3, 4, 5, 6, 0, 7, 8, 0, 0, 9, 10,
    11, 12, 0, 13, 0, 14, 0, 0, 0, 0, 0, 15, 0, 16,
    17, 0, 0, 0, 0, 0, 0, 0, 0, 18, 19, 0, 0, 20,
    0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 0, 0, 22, 0,
    0, 0, 0, 25, 26, 27, 28, 29, 30, 31, 32, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0,
};
