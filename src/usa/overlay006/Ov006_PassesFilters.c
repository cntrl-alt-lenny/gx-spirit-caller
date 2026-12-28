#include "../game/ov006_core.h"

/* gOv006_Filters[0][FILTER_FRAME] and so on: the original has these addresses by themselves. */
extern short gOv006_Filters_Frame[][FILTERS], gOv006_Filters_Level[][FILTERS];
extern short gOv006_Filters_Attribute[][FILTERS], gOv006_Filters_Type[][FILTERS];
extern short gOv006_Filters_Icon[][FILTERS], gOv006_Filters_Genre[][FILTERS];

int Ov006_PassesFilters(int list, int card) {
    int value;
    int frame;

    if (gOv006_Order.filterMask & (1 << FILTER_MARK)) {
        value = Card_HasListMark(card);
        if (value != gOv006_Filters[list][FILTER_MARK]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_FRAME)) {
        value = Card_GetFrame(card);
        switch (gOv006_Filters_Frame[list][0]) {
        case FRAMES_NORMAL_AND_EFFECT:
            if (value != FRAME_NORMAL && value != FRAME_EFFECT) {
                return 0;
            }
            break;
        case FRAMES_SPELL_AND_TRAP:
            if (value != FRAME_SPELL && value != FRAME_TRAP) {
                return 0;
            }
            break;
        default:
            if (value != gOv006_Filters_Frame[list][0]) {
                return 0;
            }
            break;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_LEVEL)) {
        value = Card_GetLevel(card);
        switch (gOv006_Filters_Level[list][0]) {
        case 0:
            if (value < 1 || value > 4) {
                return 0;
            }
            break;
        case 1:
            if (value < 5 || value > 6) {
                return 0;
            }
            break;
        case 2:
            if (value < 7) {
                return 0;
            }
            break;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_ATTRIBUTE)) {
        value = Card_GetAttribute(card);
        if (value != gOv006_Filters_Attribute[list][0]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_TYPE)) {
        value = Card_GetType(card);
        if (value != gOv006_Filters_Type[list][0]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_ICON)) {
        frame = Card_GetFrame(card);
        value = Card_GetIcon(card);
        if (frame == FRAME_SPELL) {
            if (gOv006_SpellSections[value] != gOv006_Filters_Icon[list][0]) {
                return 0;
            }
        } else if (frame == FRAME_TRAP) {
            if (gOv006_TrapSections[value] != gOv006_Filters_Icon[list][0]) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_GENRE)) {
        if (Ov006_HasGenre(card, gOv006_Filters_Genre[list][0]) == 0) {
            return 0;
        }
    }
    return 1;
}
