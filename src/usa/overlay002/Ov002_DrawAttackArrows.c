#include "../game/angle_tables.h"

#include "../game/ov002_view.h"
#include "../game/ov002_turn.h"
#include <nnsys/g2d.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int x, y; } Point;
typedef struct { u32 packed; u16 tile; } ArrowSprite;
extern char gOv002_BoardOamManager[];
extern void Touch_GetPoint(int *, int *);
extern unsigned int Touch_IsHeld(void);
extern void MTX_Rot22_(int *matrix, int a, int b);
extern u16 FX_Atan2Idx(int y, int x);
extern int Ov002_HasAttackOption(int player, int slot, int mode);
extern int Ov002_GetCardAnimationDelay(Ov002BoardCard *card);
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
/* A returned point supplies the output pointer before the four arguments. */
extern void Ov002_GetBoardPosition(Point *out, Ov002BoardEntries *board, int player, int area, int index);
extern int Ov002_CanTouchBoard(Ov002BoardMarkers *board);

/* The arrow turns towards the target, then travels from the attacker to it. */
void Ov002_DrawAttackArrows(Ov002BoardView *board) {
    int angle;
    int x;
    int y;
    int matrix[4];
    ArrowSprite arrow;
    Point start, end, pos;

    if (board->arrowState == ARROW_OFF) {
        return;
    }
    arrow.packed = 0x80002000;
    arrow.tile = 0x1529;
    if (board->arrowState >= ARROW_AIM) {
        {
            Point point;
            Ov002_GetBoardPosition(&point, &board->entries, board->attacker, board->attackerSlot,
                    0);
            start = point;
        }
        if (board->arrowState == ARROW_AIM) {
            if (Ov002_CanTouchBoard(&board->markers) != 0 && Touch_IsHeld() != 0) {
                Touch_GetPoint(&end.x, &end.y);
            } else {
                Ov002BoardLocation *cursor = &board->cursor.location;
                Point point;
                Ov002_GetBoardPosition(&point, &board->entries, cursor->player, cursor->area,
                        cursor->index);
                end = point;
            }
        } else {
            if (board->targetSlot > LAST_MONSTER_SLOT) {
                Point point;
                Ov002_GetBoardPosition(&point, &board->entries, board->target, 7, 0);
                end = point;
            } else {
                Point point;
                Ov002_GetBoardPosition(&point, &board->entries, board->target, board->targetSlot,
                        0);
                end = point;
            }
        }
        y = start.y;
        angle = (u16)-FX_Atan2Idx(start.x - end.x, y - end.y);
        if (board->arrowProgress < ARROW_TURN_END) {
            if (board->attacker == (DUEL_INFO.localPlayer ^ 1)) {
                angle -= 0x8000;
                angle *= board->arrowProgress;
                angle /= ARROW_TURN_END;
                angle += 0x8000;
            } else {
                angle = (short)angle;
                angle *= board->arrowProgress;
                angle /= ARROW_TURN_END;
            }
            angle = (u16)angle;
            x = start.x;
        } else {
            x = start.x + (board->arrowProgress - ARROW_TURN_END) * (end.x - start.x) /
                    ARROW_TURN_END;
            y = y + (board->arrowProgress - ARROW_TURN_END) * (end.y - y) / ARROW_TURN_END;
        }
        MTX_Rot22_(matrix, gSinCosTable[(angle >> 4) * 2], gSinCosTable[(angle >> 4) * 2 + 1]);
        x -= (angle > 0 && angle <= 0x8000 ? 1 : 0);
        y -= (angle > 0x4000 && angle <= 0xc000 ? 1 : 0);
        arrow.packed = (arrow.packed & 0xfe00ff00) | ((y - 16) & 255) | ((u32)((x - 16) << 23) >>
                7);
        {
            int affine = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, matrix);
            arrow.packed = (arrow.packed & 0xc1fffcff) | 0x100 | (affine << 25);
            arrow.tile = (arrow.tile & ~0x3ff) | 0x131;
        }
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &arrow, 1);
        if (board->arrowProgress > ARROW_TURN_END) {
            start.x -= (angle > 0 && angle <= 0x8000 ? 1 : 0);
            start.y -= (angle > 0x4000 && angle <= 0xc000 ? 1 : 0);
            arrow.packed = (arrow.packed & 0xfe00ff00) | ((start.y - 16) & 255) | ((u32)((start.x -
                    16) << 23) >> 7);
            arrow.tile = (arrow.tile & ~0x3ff) | 0x139;
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &arrow, 1);
        }
    }
    if (board->attackerMask < 0) {
        board->attackerMask = 0;
        for (int slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (SLOT(board->attacker, slot).card.id) {
                if (Ov002_HasAttackOption(board->attacker, slot, 1)) {
                    board->attackerMask |= 1 << slot;
                }
            }
        }
    }
    for (int slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (board->arrowState > ARROW_SELECTED && slot == board->attackerSlot) {
            continue;
        }
        if (!SLOT(board->attacker, slot).card.id) {
            continue;
        }
        if (Ov002_GetCardAnimationDelay(Ov002_FetchBoardCardEntry(&board->entries, board->attacker,
                slot, 0)) != 0) {
            continue;
        }
        if (!(board->attackerMask & (1 << slot))) {
            continue;
        }
        {
            Point point;
            Ov002_GetBoardPosition(&point, &board->entries, board->attacker, slot, 0);
            pos = point;
        }
        arrow.packed = (arrow.packed & 0xfe00ff00) | ((pos.y - 16) & 255) | ((u32)((pos.x - 16) <<
                23) >> 7);
        arrow.packed = (arrow.packed & 0xc1fffcff) |
                (board->attacker == (DUEL_INFO.localPlayer ^ 1) ? 0x30000000 : 0);
        arrow.tile = (arrow.tile & ~0x3ff) | 0x129;
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &arrow, 1);
    }
}
