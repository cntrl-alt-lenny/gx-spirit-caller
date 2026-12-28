#include "../game/multibyte_functions.h"

int wctomb(char *out, int value) {
    return data_02102878.functions->fromWide(out, value);
}
