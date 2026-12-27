#include "../game/ov002_view.h"

void Ov002_SetActionMenuEntry(Ov002ActionMenu *menu, int button, int action) {
    int *slot;

    if (action < 0) {
        return;
    }
    /* Form the indexed address first to retain the original load offset. */
    slot = (int *)((char *)((int *)menu + button) + 0x1c);
    if (action != *slot) {
        *slot = action;
    }
}
