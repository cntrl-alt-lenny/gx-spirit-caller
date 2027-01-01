#include "game/ov006_core.h"

/* By each key of gOv006_Order. Spells and traps come last, and high points and levels first. */
int Ov006_CompareCards(const void *a, const void *b) {
    int cardA = ((const CardEntry *)a)->id;
    int cardB = ((const CardEntry *)b)->id;
    int x;
    int y;
    int rankA;
    int rankB;

    if (gOv006_Order.sortKeys & SORT_KEY(SORT_NAME)) {
        x = Card_GetSortOrder(cardA);
        y = Card_GetSortOrder(cardB);
        if (x != y) {
            return x - y;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_FRAME)) {
        x = Card_GetFrame(cardA);
        y = Card_GetFrame(cardB);
        if (x != y) {
            return x - y;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_ATTACK)) {
        x = Card_GetFrame(cardA);
        y = Card_GetFrame(cardB);
        if (x == FRAME_SPELL) {
            rankA = RANK_SPELL;
        } else if (x == FRAME_TRAP) {
            rankA = RANK_TRAP;
        } else {
            rankA = RANK_MONSTER;
        }
        if (y == FRAME_SPELL) {
            rankB = RANK_SPELL;
        } else if (y == FRAME_TRAP) {
            rankB = RANK_TRAP;
        } else {
            rankB = RANK_MONSTER;
        }
        if (rankA != rankB) {
            return rankA - rankB;
        }
        if (rankA == RANK_MONSTER) {
            x = (short)Card_GetAttackOrUnknown(cardA);
            y = (short)Card_GetAttackOrUnknown(cardB);
            if (x != y) {
                return y - x;
            }
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_DEFENCE)) {
        x = Card_GetFrame(cardA);
        y = Card_GetFrame(cardB);
        if (x == FRAME_SPELL) {
            rankA = RANK_SPELL;
        } else if (x == FRAME_TRAP) {
            rankA = RANK_TRAP;
        } else {
            rankA = RANK_MONSTER;
        }
        if (y == FRAME_SPELL) {
            rankB = RANK_SPELL;
        } else if (y == FRAME_TRAP) {
            rankB = RANK_TRAP;
        } else {
            rankB = RANK_MONSTER;
        }
        if (rankA != rankB) {
            return rankA - rankB;
        }
        if (rankA == RANK_MONSTER) {
            x = (short)Card_GetDefenceOrUnknown(cardA);
            y = (short)Card_GetDefenceOrUnknown(cardB);
            if (x != y) {
                return y - x;
            }
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_ATTRIBUTE)) {
        x = Card_GetAttribute(cardA);
        y = Card_GetAttribute(cardB);
        x = gOv006_AttributeOrder[x];
        y = gOv006_AttributeOrder[y];
        if (x != y) {
            return x - y;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_TYPE)) {
        x = Card_GetType(cardA);
        y = Card_GetType(cardB);
        x = gOv006_TypeOrder[x];
        y = gOv006_TypeOrder[y];
        if (x != y) {
            return x - y;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_LEVEL)) {
        x = Card_GetLevel(cardA);
        y = Card_GetLevel(cardB);
        if (x != y) {
            return y - x;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_ICON)) {
        x = Card_GetFrame(cardA);
        y = Card_GetFrame(cardB);
        if (x == FRAME_SPELL) {
            rankA = -2;
        } else if (x == FRAME_TRAP) {
            rankA = -1;
        } else {
            rankA = x;
        }
        if (y == FRAME_SPELL) {
            rankB = -2;
        } else if (y == FRAME_TRAP) {
            rankB = -1;
        } else {
            rankB = y;
        }
        if (rankA != rankB) {
            return rankA - rankB;
        }
        if (x == FRAME_SPELL) {
            x = Card_GetIcon(cardA);
            y = Card_GetIcon(cardB);
            x = gOv006_SpellOrder[x];
            y = gOv006_SpellOrder[y];
            if (x != y) {
                return x - y;
            }
        } else if (x == FRAME_TRAP) {
            x = Card_GetIcon(cardA);
            y = Card_GetIcon(cardB);
            x = gOv006_TrapOrder[x];
            y = gOv006_TrapOrder[y];
            if (x != y) {
                return x - y;
            }
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_LIMIT)) {
        x = gOv006_CardLimits[Card_GetIndex(cardA)];
        y = gOv006_CardLimits[Card_GetIndex(cardB)];
        if (x != y) {
            return x - y;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_NEW)) {
        x = Card_IsNew(cardA) != 0;
        y = Card_IsNew(cardB) != 0;
        if (x != y) {
            return y - x;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY_THEN_FRAME) {
        x = Card_GetFrame(cardA);
        y = Card_GetFrame(cardB);
        if (x != y) {
            return x - y;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY_THEN_NAME) {
        x = Card_GetSortOrder(cardA);
        y = Card_GetSortOrder(cardB);
        if (x != y) {
            return x - y;
        }
    }
    return cardA - cardB;
}
