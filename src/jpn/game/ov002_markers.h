#ifndef GAME_OV002_MARKERS_H_
#define GAME_OV002_MARKERS_H_

#include "ov002_board.h"
#include "ov002_field.h"

/* The cursor uses bit 14 for visibility. The same bit means face up on a card. */
typedef union {
    u16 raw;
    Ov002BoardLocation location;  /* Only player, area and index have the same meaning. */
    struct { u16 player:1, area:5, index:8, visible:1, unk15:1; };
} Ov002Cursor;

enum { HAND_MASK_SHIFT = 16, MARK_FADE_TICKS = 32, LINK_TICKS = 16 };

typedef struct Ov002BoardMarkers {
    Ov002BoardEntries entries;
    int previewTicks, missedTouch, tick, opponentWait;
    u32 selectable[2];          /* low half for areas, high half for visible hand cards */
    Ov002Cursor cursor, requested, previous;
    u16 pad596;
    int pressedAgain, unk59C;
    u16 copies[10];             /* 0x5a0, tributes only. Fusion uses the card list. */
    int markCount, shownCount, materialNumber, markFade;
    Ov002BoardLocation links[16];
    int linkCount, linkTimer;   /* positive on addition, negative on resolution */
    u16 relations[2][11];
    int unusable;
} Ov002BoardMarkers;

void Ov002_AddBoardCard(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src);
void Ov002_AddChainLinkDisplay(Ov002BoardMarkers *self, int player, int area, int linkNumber);
int Ov002_CanPickCursorCard(Ov002BoardMarkers *self);
int Ov002_CanTouchBoard(Ov002BoardMarkers *board);
void Ov002_ClearSelectableMasks(Ov002BoardMarkers *board);
void Ov002_ConsumeMaterialMark(
        Ov002BoardMarkers *marks, int player, int area, int index, int fusion);
void Ov002_DrawBoardCursor(Ov002BoardMarkers *self);
void Ov002_DrawBoardTimersAndWaitIcon(Ov002BoardMarkers *board);
void Ov002_DrawChainLinks(Ov002BoardMarkers *self);
void Ov002_DrawMaterialMarks(Ov002BoardMarkers *self);
void Ov002_DrawOpponentWaitIcon(Ov002BoardMarkers *self);
void Ov002_DrawSlotRelations(Ov002BoardMarkers *self);
void Ov002_DrawUnusableZones(Ov002BoardMarkers *self);
int Ov002_GetBackRowSlotAtX(int unused, int player, int x);
int Ov002_GetBoardCursorAlpha(Ov002BoardMarkers *self);
void Ov002_HandleBoardKeys(Ov002BoardMarkers *board);
void Ov002_InitBoardView(Ov002BoardMarkers *board);
int Ov002_ShouldTreatCursorAsOpposing(Ov002BoardMarkers *self);
void Ov002_MarkTributeOrFusionMaterial(
        Ov002BoardMarkers *marks, int player, int area, int index, int fusion);
void Ov002_MoveBoardCard(
        Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src, Ov002BoardLocation *dst);
void Ov002_MoveBoardCardImmediately(
        Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src, Ov002BoardLocation *dst);
void Ov002_RefreshSelectableCards(Ov002BoardMarkers *board, int reset);
int Ov002_SelectBoardByTouch(Ov002BoardMarkers *self, int x, int y);
void Ov002_SetBoardCursor(struct Ov002BoardMarkers *board, int player, int area, int index);
void Ov002_ShowBoardCardBriefly(Ov002BoardMarkers *board, int player, int area, int index);
void Ov002_StartResolvingLinkDisplay(Ov002BoardMarkers *self, int linkNumber);

#endif /* GAME_OV002_MARKERS_H_ */
