#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

typedef struct { int x, y; } Point;
typedef struct {
    int pad;
    unsigned int unused : 3;
    unsigned int flags : 2;
    unsigned int rest : 27;
} State;
extern State gSave;
extern int data_ov002_022cd65c[];
extern int data_ov002_022ca2a8[];
extern int data_ov002_022ca2a0[];
extern int data_ov002_022ca298[];
extern Point data_ov002_022ca2b0[];

void Ov002_GetPileBasePosition(Point *out, int player, int area) {
    Point p;
    unsigned int flags;

    switch (area) {
    case FIELD_SLOT:
        p.x = data_ov002_022ca2a8[(player == (data_ov002_022cd65c[1] ^ 1)) ^ 1];
        p.y = data_ov002_022ca2a0[player == (data_ov002_022cd65c[1] ^ 1)] +
                data_ov002_022ca298[player == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case EXTRA_DECK:
        p.x = data_ov002_022ca2a8[(player == (data_ov002_022cd65c[1] ^ 1)) ^ 1];
        p.y = data_ov002_022ca2a0[player == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case DECK:
        p.x = data_ov002_022ca2a8[player == (data_ov002_022cd65c[1] ^ 1)];
        p.y = data_ov002_022ca2a0[player == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case GRAVE:
        p.x = data_ov002_022ca2a8[player == (data_ov002_022cd65c[1] ^ 1)];
        p.y = data_ov002_022ca2a0[player == (data_ov002_022cd65c[1] ^ 1)] +
                data_ov002_022ca298[player == (data_ov002_022cd65c[1] ^ 1)];
        break;
    case REMOVED: {
        area = player == (data_ov002_022cd65c[1] ^ 1);
        Point *entry = &data_ov002_022ca2b0[area];
        p.x = entry->x;
        p.y = entry->y;
        break;
    }
    }
    flags = gSave.flags;
    if (flags & 1) {
        p.x -= 24;
    }
    if (flags & 2) {
        p.y -= 16;
    }
    *out = p;
}
