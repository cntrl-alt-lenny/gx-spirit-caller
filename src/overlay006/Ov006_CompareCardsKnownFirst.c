#include "game/ov006_core.h"

/* Like Ov006_CompareCards, but a card that the player has not obtained gives nothing away: it goes
 * behind the others of its frame. */
int Ov006_CompareCardsKnownFirst(const void *a, const void *b) {
    int seenA;
    int seenB;
    int cardA;
    int cardB;
    int x;
    int y;
    int rankA;
    int rankB;

    cardA = ((const CardEntry *)a)->id;
    cardB = ((const CardEntry *)b)->id;
    seenA = Card_WasObtained(cardA);
    seenB = Card_WasObtained(cardB);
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
            x = seenA ? (short)Card_GetAttackOrUnknown(cardA) : -2;
            y = seenB ? (short)Card_GetAttackOrUnknown(cardB) : -2;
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
            x = seenA ? (short)Card_GetDefenceOrUnknown(cardA) : -2;
            y = seenB ? (short)Card_GetDefenceOrUnknown(cardB) : -2;
            if (x != y) {
                return y - x;
            }
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_ATTRIBUTE)) {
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
            x = Card_GetAttribute(cardA);
            y = Card_GetAttribute(cardB);
            rankA = seenA ? gOv006_AttributeOrder[x] : RANK_UNKNOWN;
            rankB = seenB ? gOv006_AttributeOrder[y] : RANK_UNKNOWN;
            if (rankA != rankB) {
                return rankA - rankB;
            }
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_TYPE)) {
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
            x = Card_GetType(cardA);
            y = Card_GetType(cardB);
            rankA = seenA ? gOv006_TypeOrder[x] : RANK_UNKNOWN;
            rankB = seenB ? gOv006_TypeOrder[y] : RANK_UNKNOWN;
            if (rankA != rankB) {
                return rankA - rankB;
            }
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_LEVEL)) {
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
            x = seenA ? Card_GetLevel(cardA) : -1;
            y = seenB ? Card_GetLevel(cardB) : -1;
            if (x != y) {
                return y - x;
            }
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
            rankA = seenA ? gOv006_SpellOrder[x] : RANK_UNKNOWN;
            rankB = seenB ? gOv006_SpellOrder[y] : RANK_UNKNOWN;
            if (rankA != rankB) {
                return rankA - rankB;
            }
        } else if (x == FRAME_TRAP) {
            x = Card_GetIcon(cardA);
            y = Card_GetIcon(cardB);
            rankA = seenA ? gOv006_TrapOrder[x] : RANK_UNKNOWN;
            rankB = seenB ? gOv006_TrapOrder[y] : RANK_UNKNOWN;
            if (rankA != rankB) {
                return rankA - rankB;
            }
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_LIMIT)) {
        x = seenA ? gOv006_CardLimits[Card_GetIndex(cardA)] : RANK_UNKNOWN;
        y = seenB ? gOv006_CardLimits[Card_GetIndex(cardB)] : RANK_UNKNOWN;
        if (x != y) {
            return x - y;
        }
    }
    if (gOv006_Order.sortKeys & SORT_KEY(SORT_NEW)) {
        x = seenA ? (Card_IsNew(cardA) != 0) : -1;
        y = seenB ? (Card_IsNew(cardB) != 0) : -1;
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
