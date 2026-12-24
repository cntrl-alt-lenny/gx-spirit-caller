#include "../game/ov005_core.h"

void Ov005_SetTouchCallback(TreeList *list, void (*onTouch)(int id, ScrollBarArea *row)) {
    list->onTouch = onTouch;
}

void Ov005_SetScrollCallback(TreeList *list, int (*onScrolled)(void)) {
    list->onScrolled = onScrolled;
}
