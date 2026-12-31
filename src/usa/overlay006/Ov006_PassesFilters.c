#include "../game/ov006_core.h"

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
        switch (gOv006_Filters[list][FILTER_FRAME]) {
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
            if (value != gOv006_Filters[list][FILTER_FRAME]) {
                return 0;
            }
            break;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_LEVEL)) {
        value = Card_GetLevel(card);
        switch (gOv006_Filters[list][FILTER_LEVEL]) {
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
        if (value != gOv006_Filters[list][FILTER_ATTRIBUTE]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_TYPE)) {
        value = Card_GetType(card);
        if (value != gOv006_Filters[list][FILTER_TYPE]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_ICON)) {
        frame = Card_GetFrame(card);
        value = Card_GetIcon(card);
        if (frame == FRAME_SPELL) {
            if (gOv006_SpellSections[value] != gOv006_Filters[list][FILTER_ICON]) {
                return 0;
            }
        } else if (frame == FRAME_TRAP) {
            if (gOv006_TrapSections[value] != gOv006_Filters[list][FILTER_ICON]) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_GENRE)) {
        if (Ov006_HasGenre(card, gOv006_Filters[list][FILTER_GENRE]) == 0) {
            return 0;
        }
    }
    return 1;
}
