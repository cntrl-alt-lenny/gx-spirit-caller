#include "../game/multibyte_functions.h"

int __wctomb_noconv(char *out, int value) {
    if (out == 0) {
        return 0;
    }
    *out = (char)value;
    return 1;
}
