#include "../game/ov006_core.h"

/* gOv006_Filters[0][FILTER_FRAME] and so on: the original has these addresses by themselves. */
extern short data_ov006_0224f2e2[][FILTERS], data_ov006_0224f2e4[][FILTERS];
extern short data_ov006_0224f2e6[][FILTERS], data_ov006_0224f2e8[][FILTERS];
extern short data_ov006_0224f2ea[][FILTERS], data_ov006_0224f2ec[][FILTERS];

int Ov006_PassesFilters(int list, int card) {
    int value;
    int frame;

    if (gOv006_Order.filterMask & (1 << FILTER_MARK)) {
        value = func_0202bb88(card);
        if (value != gOv006_Filters[list][FILTER_MARK]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_FRAME)) {
        value = Card_GetFrame(card);
        switch (data_ov006_0224f2e2[list][0]) {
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
            if (value != data_ov006_0224f2e2[list][0]) {
                return 0;
            }
            break;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_LEVEL)) {
        value = Card_GetLevel(card);
        switch (data_ov006_0224f2e4[list][0]) {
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
        if (value != data_ov006_0224f2e6[list][0]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_TYPE)) {
        value = Card_GetType(card);
        if (value != data_ov006_0224f2e8[list][0]) {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_ICON)) {
        frame = Card_GetFrame(card);
        value = Card_GetIcon(card);
        if (frame == FRAME_SPELL) {
            if (gOv006_SpellSections[value] != data_ov006_0224f2ea[list][0]) {
                return 0;
            }
        } else if (frame == FRAME_TRAP) {
            if (gOv006_TrapSections[value] != data_ov006_0224f2ea[list][0]) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (gOv006_Order.filterMask & (1 << FILTER_GENRE)) {
        if (Ov006_HasGenre(card, data_ov006_0224f2ec[list][0]) == 0) {
            return 0;
        }
    }
    return 1;
}
