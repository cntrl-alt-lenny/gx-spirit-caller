/* Time formats, character order and conversion functions. Only the last has known readers. */
#include "../game/multibyte_functions.h"

MultibyteState gMultibyteState = {
    &gTimeFormats,
    &gAsciiCharacterOrder,
    &gNoconvMultibyteFuncs,
};
