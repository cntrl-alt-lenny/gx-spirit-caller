#include "../game/ov005_local.h"

/* Without icons per row the list stays as it is. */
void Ov005_SetTreeListIcons(TreeList *list, int iconsPerRow, void **iconCells, void *animationBank,
    void *cellBank) {
    if (iconsPerRow == 0) {
        return;
    }
    list->iconsPerRow = iconsPerRow;
    list->iconCells = iconCells;
    list->animationBank = animationBank;
    list->cellBank = cellBank;
    list->icons = Memory_AllocForGroup(
        iconsPerRow * (sizeof(ListIcon) * (list->height * 8 / 16 + 2)), 4, 0);
}
