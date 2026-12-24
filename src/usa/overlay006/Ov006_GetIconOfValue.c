#include "../game/ov006_core.h"

/* The item for a value of a sort order or a filter, or -1. */
int Ov006_GetIconOfValue(Popup *popup, int icons, int value) {
    ValueIcon *table;
    int count;
    int i;

    table = 0;
    switch (icons) {
    case ICONS_SORT:
        table = gOv006_SortIcons;
        count = 10;
        break;
    case ICONS_MARK:
        table = gOv006_MarkIcons;
        count = 3;
        break;
    case ICONS_FRAME:
        table = gOv006_FrameIcons;
        count = 9;
        break;
    case ICONS_LEVEL:
        table = gOv006_LevelIcons;
        count = 4;
        break;
    case ICONS_ATTRIBUTE:
        table = gOv006_AttributeIcons;
        count = 10;
        break;
    case ICONS_TYPE:
        table = gOv006_TypeIcons;
        count = 22;
        break;
    case ICONS_ICON:
        table = gOv006_SpellTrapIcons;
        count = 10;
        break;
    case ICONS_GENRE:
        table = gOv006_GenreIcons;
        count = 35;
        break;
    case ICONS_LIMIT:
        table = gOv006_LimitIcons;
        count = 4;
        break;
    }
    if (table == 0) {
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (value == table[i].value) {
            return table[i].icon;
        }
    }
    return -1;
}
