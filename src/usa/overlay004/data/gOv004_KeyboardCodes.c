#include "../../game/ov004_values.h"
const unsigned short *gOv004_KeyboardCharacters[3] = {
    gOv004_KeyCharactersPlain,
    gOv004_KeyCharactersShift,
    gOv004_KeyCharactersCaps,
};

const unsigned char *gOv004_KeyboardCodes[3] = {
    gOv004_KeyCodesPlain,
    gOv004_KeyCodesShift,
    gOv004_KeyCodesCaps,
};

int gOv004_FunctionKeySounds[4] = {0, 0, 0, 2};
