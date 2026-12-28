#include "../game/ov002_field.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_view.h"
#include "../game/scene2d.h"

struct Point { int x, y; };
extern int gOv002_HandCardY[];
extern const int gOv002_HandArrowX[];       /* x of the two scroll arrows */
extern void Ov002_GetHandCardPosition(struct Point *out, Ov002HandView *hand, int index);
extern unsigned int Touch_IsPressed(void);
extern unsigned int Touch_IsHeld(void);

static inline int canLeft(Ov002HandView *hand) {
    if (hand->first > 0) {
        return 1;
    } else {
        return 0;
    }
}

static inline int canRight(Ov002HandView *hand) {
    if (hand->first < hand->count - HAND_WINDOW) {
        return 1;
    } else {
        return 0;
    }
}

/* Return the touched hand index or -1. Arrow presses pick the next card outside the
 * window immediately. Holds repeat below -16 on the left or above 16 on the right. */
int Ov002_HitTestHand(Ov002HandView *hand, int x, int y) {
    struct Point point, firstPosition;
    int first, distance, hold;

    if (gSave.duelLayout & 2) {
        y += 16;
    }
    distance = y - (gOv002_HandCardY[hand->player == (DUEL_INFO.localPlayer ^ 1)] - 13);
    if (distance >= 0 && distance < 26) {
        first = hand->first;
        Ov002_GetHandCardPosition(&firstPosition, hand, first);
        point = firstPosition;
        /* The opponent's cards run from right to left. */
        if (hand->player == (DUEL_INFO.localPlayer ^ 1)) {
            int distance, column;

            distance = -(x - (point.x + 11));
            column = distance / 22;
            if (distance >= 0 &&
                    column < (hand->count > HAND_WINDOW ? HAND_WINDOW : hand->count)) {
                if (distance % 22 < 2) {
                    return -1;
                }
                return column + first;
            }
        } else {
            int distance, column;

            distance = x - (point.x - 11);
            column = distance / 22;
            if (distance >= 0 &&
                    column < (hand->count > HAND_WINDOW ? HAND_WINDOW : hand->count)) {
                if (distance % 22 < 2) {
                    return -1;
                }
                return column + first;
            }
        }
        if (gSave.duelLayout & 1) {
            x += 24;
        }
        if ((unsigned int)canLeft(hand) > 0) {
            distance = gOv002_HandArrowX[hand->player == (DUEL_INFO.localPlayer ^ 1)];
            if (x >= distance - 12 && x < distance + 12) {
                hand->highlightedArrow = -1;
                if (Touch_IsPressed()) {
                    return hand->first - 1;
                }
                if (Touch_IsHeld()) {
                    hold = hand->arrowHold - 1;
                    if (hold >= -1) {
                        hold = -1;
                    }
                    hand->arrowHold = hold;
                    if (hold < -16) {
                        hand->arrowHold = 0;
                        return hand->first - 1;
                    }
                }
            }
        }
        if ((unsigned int)canRight(hand) > 0) {
            distance = gOv002_HandArrowX[(hand->player == (DUEL_INFO.localPlayer ^ 1)) ^ 1];
            if (x >= distance - 12 && x < distance + 12) {
                hand->highlightedArrow = 1;
                if (Touch_IsPressed()) {
                    return hand->first + HAND_WINDOW;
                }
                if (Touch_IsHeld()) {
                    hold = hand->arrowHold + 1;
                    if (hold < 1) {
                        hold = 1;
                    }
                    hand->arrowHold = hold;
                    if (hold > 16) {
                        hand->arrowHold = 0;
                        return hand->first + HAND_WINDOW;
                    }
                }
            }
        }
    }
    return -1;
}
