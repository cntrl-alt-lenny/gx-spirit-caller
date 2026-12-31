#include "../game/display_tables.h"

int OBJSizeToShape(const unsigned char *p) {
    return gObjSizeToShape[p[1]][p[0]];
}
