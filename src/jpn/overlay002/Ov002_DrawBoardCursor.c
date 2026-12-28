#include "../game/angle_tables.h"

struct Ov002BoardView;
#include "../game/scene2d.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_view.h"
#include "../game/ov002_turn.h"

typedef struct { int x, y; } Point;

#define ATTR01_POSITION_MASK (ATTR01_X(-1) | ATTR01_Y(-1))
#define ATTR2_TILE_MASK 0x3ff
#define RGB(red, green, blue) ((red) | ((green) << 5) | ((blue) << 10))

/* Places of the marker pictures in sprite memory; a tile number counts steps of 128 bytes. */
enum { MARKER_PICTURE = 0xb980, MARKER_STEP = 0x200, DECK_ARROW_STEP = 0x400 };

extern char gOv002_BoardOamManager[];
extern int Ov002_IsKind1SelectionActive(unsigned short *active);
extern void Ov002_GetBoardPosition(Point *out, Ov002BoardEntries *board, int player, int area, int index);
extern int Ov002_CanTouchBoard(Ov002BoardMarkers *board);
extern int Ov002_IsCursorOnOpponentCard(Ov002BoardMarkers *self);
extern int Ov002_GetBoardCursorAlpha(Ov002BoardMarkers *self);

/* While a choice is open, marks what can be picked among the areas below REMOVED and the hand cards
 * in view, or only the local player's deck when it is time to draw. The markers of the touched card
 * move faster. Then draws the cursor itself, in other colours if Ov002_IsCursorOnOpponentCard. */
void Ov002_DrawBoardCursor(Ov002BoardMarkers *self) {
    int colours[6];
    Sprite sprite;
    Point deck, zone, card;
    Sprite cursor;
    Point cursorPosition;
    Point deckResult, zoneResult, cardResult, cursorResult;
    int normalPicture, touchedPicture, player, i, touched, picture, n, alpha;

    if (gOv002_ActionMenu.active != 0) {
        sprite.attr01 = ATTR01_32X32;
        sprite.attr2 = ATTR2_PALETTE(3) | ATTR2_PRIORITY(1) | MARKER_PICTURE / 128;
        if (Ov002_IsKind1SelectionActive(&gOv002_ActionMenu.active) != 0) {
            Ov002_GetBoardPosition(&deckResult, &self->entries, DUEL_INFO.localPlayer, DECK, 0);
            deck = deckResult;
            n = gSharedState.frame;
            sprite.attr2 &= ~ATTR2_PRIORITY(3);
            sprite.attr01 = (sprite.attr01 & ~ATTR01_POSITION_MASK) |
                    ATTR01_Y(deck.y - 32 + ((gSinCosTable[((u16)(n << 11) >> 4) * 2] * 4) >> 12)) |
                    ATTR01_X(deck.x - 16);
            sprite.attr01 |= ATTR01_256_COLOURS;
            sprite.attr01 &= ~ATTR01_MODE_MASK;
            sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(1);
            n = ((n / 16) & 1) * DECK_ARROW_STEP + MARKER_PICTURE;
            sprite.attr2 = (sprite.attr2 & ~ATTR2_TILE_MASK) | (n / 128);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        } else {
            normalPicture = (((u32)self->tick >> 1) & 3) * MARKER_STEP;
            touchedPicture = (self->tick & 3) * MARKER_STEP;
            for (player = 0; player < 2; player++) {
                if (player == self->previous.player && Touch_IsHeld() != 0 &&
                        Ov002_CanTouchBoard(self) != 0) {
                    touched = self->previous.area;
                } else {
                    touched = -1;
                }
                for (i = 0; i < REMOVED; i++) {
                    if ((self->selectable[player] & (1 << i)) && i != HAND) {
                        picture = touched == i ? touchedPicture : normalPicture;
                        Ov002_GetBoardPosition(&zoneResult, &self->entries, player, i, 0);
                        zone = zoneResult;
                        sprite.attr01 = (sprite.attr01 & ~ATTR01_POSITION_MASK) |
                                ATTR01_Y(zone.y - 16) | ATTR01_X(zone.x - 16);
                        n = picture + MARKER_PICTURE + ((i < FIELD_SLOT) << 11);
                        sprite.attr2 = (sprite.attr2 & ~ATTR2_TILE_MASK) | (n / 128);
                        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
                    }
                }
                if (player == self->previous.player && self->previous.area == HAND &&
                        Touch_IsHeld() != 0 && Ov002_CanTouchBoard(self) != 0) {
                    touched = self->previous.index;
                } else {
                    touched = -1;
                }
                n = self->entries.hands[player].count;
                if (n >= HAND_WINDOW) {
                    n = HAND_WINDOW;
                }
                for (i = n - 1; i >= 0; i--) {
                    int handIndex = i + self->entries.hands[player].first;
                    if (self->selectable[player] & (1 << (i + HAND_MASK_SHIFT))) {
                        picture = touched == handIndex ? touchedPicture : normalPicture;
                        Ov002_GetBoardPosition(&cardResult, &self->entries, player, HAND,
                                handIndex);
                        card = cardResult;
                        sprite.attr01 = (sprite.attr01 & ~ATTR01_POSITION_MASK) |
                                ATTR01_Y(card.y - 16) | ATTR01_X(card.x - 16);
                        n = picture + MARKER_PICTURE;
                        sprite.attr2 = (sprite.attr2 & ~ATTR2_TILE_MASK) | (n / 128);
                        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
                    }
                }
            }
        }
    }
    if (!((volatile Ov002Cursor *)&self->cursor)->visible) {
        return;
    }
    if ((self->previewTicks & 4) || self->missedTouch != 0) {
        return;
    }
    Ov002_GetBoardPosition(&cursorResult, &self->entries, self->cursor.player, self->cursor.area,
            self->cursor.index);
    cursorPosition = cursorResult;
    cursor.attr01 = ATTR01_X(cursorPosition.x - 16) |
            (ATTR01_Y(cursorPosition.y - 16) | ATTR01_32X32);
    cursor.attr2 = ATTR2_PRIORITY(1);
    if (self->cursor.area <= FIELD_SLOT - 1) {
        cursor.attr2 = (cursor.attr2 & ~ATTR2_TILE_MASK) | 4;
    }
    NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &cursor, 1);
    if (Ov002_IsCursorOnOpponentCard(self) != 0) {
        colours[0] = 31;
        colours[1] = 24;
        colours[2] = 28;
        colours[3] = 31;
        colours[4] = 3;
        colours[5] = 18;
    } else {
        colours[0] = 0;
        colours[1] = 31;
        colours[2] = 30;
        colours[3] = 0;
        colours[4] = 14;
        colours[5] = 31;
    }
    alpha = 0;
    if (gOv002_DuelScene.inputState == 0) {
        alpha = Ov002_GetBoardCursorAlpha(self);
    }
    /* The larger alpha is, the nearer the two colours come to white. */
    n = 256 - alpha;
    for (i = 0; i < 6; i++) {
        colours[i] = 31 + (((colours[i] - 31) * n) >> 8);
    }
    DB_OBJ_PALETTE(0)[15] = RGB(colours[0], colours[1], colours[2]);
    DB_OBJ_PALETTE(0)[14] = RGB(colours[3], colours[4], colours[5]);
}
