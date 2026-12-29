#include "../game/ov008_core.h"

/* Moves the list to where the pen is on the scroll bar. */
void Ov008_ScrollPackList(int x) {
    int old = gOv008_PackList.first;
    int first = gOv008_Shop.packCount - COLUMNS;
    int now;
    int moved;
    int distance = x - 52;

    if (x < 52) {
        first = 0;
    } else if (x <= 202) {
        first = distance * first / 150;
    }
    gOv008_PackList.first = first;
    now = gOv008_PackList.first;
    if (now == old) {
        return;
    }
    moved = now - old;
    if ((moved >= 0 ? moved : -moved) >= LIST_SLOTS) {
        Ov008_LoadPackPictures();
        return;
    }
    if (old < now) {
        Ov008_LoadScrolledPacks(moved, 1);
    } else {
        Ov008_LoadScrolledPacks(old - now, 0);
    }
}
