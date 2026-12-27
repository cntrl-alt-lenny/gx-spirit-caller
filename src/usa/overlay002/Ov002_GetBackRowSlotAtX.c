#include "../game/ov002_markers.h"

typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 unk0;
    u32 unk4;
} Data;

extern Data gSave;
extern Data data_ov002_022cd65c;

s32 Ov002_GetBackRowSlotAtX(s32 unused, s32 player, s32 x) {
    s32 column;
    if (((gSave.unk4 << 27) >> 30) & 1) {
        x += 24;
    }
    column = (x - 70) / 28;
    if (column <= 0) {
        column = 0;
    }
    if (column > 4) {
        column = 4;
    }
    if (player == (data_ov002_022cd65c.unk4 ^ 1)) {
        return 9 - column;
    }
    return column + FIRST_BACK_ROW;
}
