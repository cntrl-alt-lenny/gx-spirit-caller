#include "../game/multibyte_functions.h"

int wctomb(char *out, int value) {
    return gMultibyteState.functions->fromWide(out, value);
}
