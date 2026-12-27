#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

struct Point { int x, y; };
struct Flags { unsigned int pad; unsigned int low:3; unsigned int offset:2; unsigned int rest:27; };
extern int data_ov002_022cd65c[];
extern int data_ov002_022ca280[];
extern int data_ov002_022ca290[];
extern struct Flags gSave;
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

int Ov002_HitTestHand(Ov002HandView *hand, int x, int y) {
    struct Point firstPosition, p;
    int first, d, n;

    if (gSave.offset & 2) {
        y += 16;
    }
    d = y - (data_ov002_022ca280[hand->player == (data_ov002_022cd65c[1] ^ 1)] - 13);
    if (d >= 0 && d < 26) {
        first = hand->first;
        Ov002_GetHandCardPosition(&p, hand, first);
        firstPosition = p;
        if (hand->player == (data_ov002_022cd65c[1] ^ 1)) {
            int d, n;
            d = -(x - (firstPosition.x + 11));
            n = d / 22;
            if (d >= 0 && n < (hand->count > HAND_WINDOW ? HAND_WINDOW : hand->count)) {
                if (d % 22 < 2) {
                    return -1;
                }
                return n + first;
            }
        } else {
            int d, n;
            d = x - (firstPosition.x - 11);
            n = d / 22;
            if (d >= 0 && n < (hand->count > HAND_WINDOW ? HAND_WINDOW : hand->count)) {
                if (d % 22 < 2) {
                    return -1;
                }
                return n + first;
            }
        }
        if (gSave.offset & 1) {
            x += 24;
        }
        if ((unsigned int)canLeft(hand) > 0) {
            d = data_ov002_022ca290[hand->player == (data_ov002_022cd65c[1] ^ 1)];
            if (x >= d - 12 && x < d + 12) {
                hand->unkB8 = -1;
                if (Touch_IsPressed()) {
                    return hand->first - 1;
                }
                if (Touch_IsHeld()) {
                    n = hand->unkAC - 1;
                    if (n >= - 1) {
                        n = -1;
                    }
                    hand->unkAC = n;
                    if (n < -16) {
                        hand->unkAC = 0;
                        return hand->first - 1;
                    }
                }
            }
        }
        if ((unsigned int)canRight(hand) > 0) {
            d = data_ov002_022ca290[(hand->player == (data_ov002_022cd65c[1] ^ 1)) ^ 1];
            if (x >= d - 12 && x < d + 12) {
                hand->unkB8 = 1;
                if (Touch_IsPressed()) {
                    return hand->first + HAND_WINDOW;
                }
                if (Touch_IsHeld()) {
                    n = hand->unkAC + 1;
                    if (n < 1) {
                        n = 1;
                    }
                    hand->unkAC = n;
                    if (n > 16) {
                        hand->unkAC = 0;
                        return hand->first + HAND_WINDOW;
                    }
                }
            }
        }
    }
    return -1;
}
