#include "../game/ov008_core.h"

/* Moves the page to where the pen is on the scroll bar. The cursor stays on a card only when the
 * pack in its row is open. */
void Ov008_ScrollOpeningPage(int y) {
    int first = gOv008_OpeningPage.first;
    int old, moved;

    Ov008_GetTouchedScroll(y, &first, gOv008_OpeningPage.count - OPENING_ROWS);
    if (first == gOv008_OpeningPage.first) {
        return;
    }
    old = gOv008_OpeningPage.first;
    gOv008_OpeningPage.first = first;
    first = old;
    moved = gOv008_OpeningPage.first - first;
    if ((moved >= 0 ? moved : -moved) >= OPENING_SLOTS) {
        Ov008_LoadPacksAndCards();
    } else if (gOv008_OpeningPage.first > first) {
        Ov008_LoadScrolledPacksAndCards(moved, 1);
    } else {
        Ov008_LoadScrolledPacksAndCards(first - gOv008_OpeningPage.first, 0);
    }
    if (!IS_OPENED(CHOSEN_COPY)) {
        gOv008_OpeningPage.card = 0;
    }
}
