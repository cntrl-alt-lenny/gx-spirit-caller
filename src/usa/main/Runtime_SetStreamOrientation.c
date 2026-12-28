#include "../game/standard_file.h"

enum { UNORIENTED, BYTE_STREAM, WIDE_STREAM };
typedef struct {
    unsigned int : 10, orientation : 2, : 20;
} StreamMode;

int Runtime_SetStreamOrientation(StandardFile *standard, int value) {
    int result;

    if (standard == 0 || standard->kind == 0) {
        return 0;
    }
    switch (((StreamMode *)&standard->mode)->orientation) {
    case UNORIENTED:
        if (value > 0) {
            ((StreamMode *)&standard->mode)->orientation = WIDE_STREAM;
        } else if (value < 0) {
            ((StreamMode *)&standard->mode)->orientation = BYTE_STREAM;
        }
        result = value;
        break;
    case BYTE_STREAM:
        result = -1;
        break;
    case WIDE_STREAM:
        result = 1;
        break;
    default:
        result = value;
        break;
    }
    return result;
}
