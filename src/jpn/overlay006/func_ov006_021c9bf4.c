#include "../game/ov006_core.h"

/* What the player chooses at a place: an item, or in a menu to jump a section that has cards. -1 is
 * nothing. */
int Ov006_GetPopupChoice(Popup *popup, int column, int row) {
    int value;
    int index;
    CardStore *store;

    value = popup->columns;
    index = value * row + column;
    switch (popup->menu) {
    case MENU_JUMP_LETTER:
        store = &gOv006_CardStore;
        value = gSave.language != LANGUAGE_JAPANESE ? gOv006_LetterJumpAscii[index]
            : (u16)((u8)gOv006_LetterJumpKana.letters[index][1]
                | ((u8)gOv006_LetterJumpKana.letters[index][0] << 8));
        value = Ov006_GetLetterSection(store, value);
        goto checkSection;
    case MENU_JUMP_FRAME:
        value = Ov006_GetValueOfIcon(popup, ICONS_FRAME, Ov006_GetPopupItem(popup, column, row));
        goto checkSection;
    case MENU_JUMP_POINTS:
        value = gOv006_PointsJumpSections[index];
        goto checkSection;
    case MENU_JUMP_LEVEL:
        value = gOv006_LevelJumpSections[index];
        goto checkSection;
    case MENU_JUMP_ATTRIBUTE:
        value = Ov006_GetValueOfIcon(popup, ICONS_ATTRIBUTE,
            Ov006_GetPopupItem(popup, column, row));
        goto checkSection;
    case MENU_JUMP_TYPE:
        value = Ov006_GetValueOfIcon(popup, ICONS_TYPE, Ov006_GetPopupItem(popup, column, row));
        goto checkSection;
    case MENU_JUMP_ICON:
        value = Ov006_GetValueOfIcon(popup, ICONS_ICON, Ov006_GetPopupItem(popup, column, row));
        goto checkSection;
    case MENU_JUMP_LIMIT:
        value = Ov006_GetValueOfIcon(popup, ICONS_LIMIT, Ov006_GetPopupItem(popup, column, row));
        goto checkSection;
    case MENU_JUMP_NEW:
        value = gOv006_NewJumpSections[index];
    checkSection:
        if (value >= 0) {
            if (Ov006_GetSectionStart(&gOv006_CardStore, popup->list, value, popup->copies) < 0) {
                value = -1;
            }
        } else {
            value = -1;
        }
        break;
    default:
        value = Ov006_GetPopupItem(popup, column, row);
        break;
    }
    if (popup->disabled[index / 32] & (1U << (index % 32))) {
        value = -1;
    }
    return value;
}
