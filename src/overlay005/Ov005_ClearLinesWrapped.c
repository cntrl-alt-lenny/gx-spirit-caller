#include "game/ov005_local.h"

/* Ov005_ClearLines for any y: the picture has 256 lines and starts again behind the last one. */
void Ov005_ClearLinesWrapped(TreeList *list, int page, int y, int count) {
    int start = y & 0xff;

    if (start + count <= 256) {
        Ov005_ClearLines(list, page, start, count);
        return;
    }
    Ov005_ClearLines(list, page, start, 256 - start);
    Ov005_ClearLines(list, page, 0, count - (256 - start));
}
