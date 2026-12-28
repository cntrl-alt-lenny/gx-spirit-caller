#include "../../game/multibyte_functions.h"

MultibyteFunctions gNoconvMultibyteFuncs = {
    __mbtowc_noconv,
    __wctomb_noconv,
};
