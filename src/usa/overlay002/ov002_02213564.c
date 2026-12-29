#include "../game/ov002_field_selection.h"

/* Selection filter that lets nothing be picked: the cards are only shown. */
int Ov002_RejectRevealSelection(int player, int area, int index) {
    return 0;
}
