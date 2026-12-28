#include "../game/ov002_board.h"

struct Point { int x, y; };
struct Flags { unsigned int pad; unsigned int low:3; unsigned int offset:2; unsigned int rest:27; };
extern int gOv002_DuelInfo[];
extern const int gOv002_HandScrolledBaseX[];
extern int gOv002_HandCardY[];
extern struct Flags gSave;

void Ov002_GetHandCardPosition(struct Point *out, Ov002HandView *hand, int index) {
    struct Point p;
    int spacing, count, localPlayer, player, opponent;

    localPlayer = gOv002_DuelInfo[1];
    player = hand->player;
    opponent = localPlayer ^ 1;
    spacing = (1 - 2 * (player == opponent)) * 22;
    count = hand->count;
    int lift;
    unsigned int flags;
    if (count == 0) {
        p.x = 140;
    } else if (count <= HAND_WINDOW) {
        p.x = 140 - ((count - 1) * spacing + (player == localPlayer)) / 2 + index * spacing;
    } else {
        int offset = index - hand->first;
        int base;
        if (offset < -1) {
            offset = -1;
        }
        base = gOv002_HandScrolledBaseX[player == opponent];
        if (offset >= HAND_WINDOW) {
            offset = HAND_WINDOW;
        }
        p.x = base + offset * spacing;
    }
    lift = hand->shuffleTicks - 8;
    if (lift < 0) {
        lift = -lift;
    }
    lift = (8 - lift) * 3;
    p.y = gOv002_HandCardY[player == opponent] + (player == opponent ? -lift : lift);
    flags = gSave.offset;
    if (flags & 1) {
        p.x -= 24;
    }
    if (flags & 2) {
        p.y -= 16;
    }
    *out = p;
}
