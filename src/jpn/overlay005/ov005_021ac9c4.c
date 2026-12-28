#include "../game/ov005_core.h"

void Ov005_SetTouchCallback(TreeList *list, void (*onTouch)(int id, ScrollBarArea *row)) {
    list->onTouch = onTouch;
}

struct SoundEntry;
void Ov005_SetScrollCallback(TreeList *list, struct SoundEntry *(*onScrolled)(void)) {
    list->onScrolled = onScrolled;
}
