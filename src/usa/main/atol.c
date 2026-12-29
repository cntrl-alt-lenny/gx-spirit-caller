#include "../game/string_source.h"
#include <runtime/stdio.h>

int atol(const char *text) {
    return strtol(text, 0, 0xa);
}
