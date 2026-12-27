#include "../game/ov002_view.h"
#include "../game/ov002_turn.h"
#include "game/ov002_dialog.h"

extern Ov002Dialog data_ov002_022d10dc;
extern struct { char pad[0x20]; int dirty; } data_ov002_022d1968;
extern struct { char pad[0xec]; u16 id; } data_ov002_022d1830;
extern void Touch_GetPoint(int *, int *);
extern unsigned int Touch_IsPressed(void), Touch_IsReleased(void), Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov002_021ca618(int idx);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_UpdateBoardCard(Ov002BoardCard *card);
extern void Ov002_UpdateHandView(Ov002HandView *hand);
extern void Ov002_UpdatePileView(Ov002PileView *pile);
extern int func_ov002_022a15ec(Ov002Dialog *dialog);
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern int Ov002_SelectBoardByTouch(Ov002BoardView *self, int, int);
extern void Ov002_HandleBoardKeys(Ov002BoardView *board);
extern int Ov002_CanPickCursorCard(Ov002BoardView *self);
/* This caller passes board to both helpers, which ignore it. */
extern void Ov002_LoadOpponentWaitIcon(Ov002BoardView *);
extern int Ov002_CanTouchBoard(Ov002BoardView *board);
extern void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, u16 active);
extern int Ov002_OpenActionMenu(void *self, int selectFirst);
extern void Ov002_ConfirmFieldSelection(Ov002ActionMenu *self);
extern void Ov002_PressActionButton(void *menu, int button);
extern void Ov002_ShowCardTextForId(Ov002CardText *view, int cardId);

void Ov002_UpdateBoard(Ov002BoardView *board) {
    int player, index;
    int x, y, releaseX, releaseY;
    Ov002Selection previous, flags;
    int changed, hit;
    Ov002BoardCard *card;

    board->missedTouch = 0;
    if (func_ov002_021ca618(DUEL_INFO.localPlayer ^ 1)) {
        board->opponentWait++;
        if (board->opponentWait == 30) {
            Ov002_SetActionMenuActive(&data_ov002_022d19bc, 1);
            Ov002_LoadOpponentWaitIcon(board);
        }
    } else {
        if (board->opponentWait != 0 && !func_ov002_021ca618(DUEL_INFO.localPlayer) &&
                data_ov002_022d19bc.active != 0) {
            if (data_ov002_022d0e4c.cardText) {
                Ov002_SetCardTextView(0);
            }
            Ov002_SetActionMenuActive(&data_ov002_022d19bc, 0);
        }
        board->opponentWait = 0;
    }
    switch (data_ov002_022d0e4c.inputDelay > 0) {
    case 0:
        if ((func_ov002_021ca618(DUEL_INFO.localPlayer) || board->opponentWait >= 15) &&
                !func_ov002_022a15ec(&data_ov002_022d10dc)) {
            if (Touch_IsHeld()) {
                if (Ov002_CanTouchBoard(board) || data_ov002_022d10dc.active) {
                    changed = data_ov002_022d0e4c.inputState != 0;
                    data_ov002_022d0e4c.inputState = 0;
                    Touch_GetPoint(&x, &y);
                    previous.raw = board->cursor.raw;
                    hit = Ov002_SelectBoardByTouch(board, x, y);
                    if (changed ||
                            previous.location.player != board->cursor.location.player ||
                                    previous.location.area != board->cursor.location.area ||
                                    previous.location.index != board->cursor.location.index) {
                        data_ov002_022d1968.dirty = 1;
                        data_ov002_022d1830.id = 0xffff;
                        if (Touch_IsPressed()) {
                            Sound_PlayEffect(0x38, -1, 0, 3);
                        }
                    }
                    if (!hit) {
                        board->missedTouch = 1;
                    }
                    if (Touch_IsPressed() && hit) {
                        if (board->previous.raw == board->cursor.raw) {
                            board->pressedAgain = 1;
                            if (Touch_IsPressedTwice()) {
                                switch (data_ov002_022d19bc.actions[0]) {
                                case 0:
                                case 1:
                                    Ov002_PressActionButton(&data_ov002_022d19bc, 0);
                                    break;
                                }
                            }
                        }
                        board->previous.raw = board->cursor.raw;
                    }
                }
            } else if (Touch_IsReleased()) {
                if (Ov002_CanTouchBoard(board)) {
                    Touch_GetPoint(&releaseX, &releaseY);
                    if (Ov002_SelectBoardByTouch(board, releaseX, releaseY) &&
                            data_ov002_022d19bc.active &&
                            board->previous.raw == board->cursor.raw) {
                        if (Ov002_CanPickCursorCard(board)) {
                            Ov002_ConfirmFieldSelection(&data_ov002_022d19bc);
                        } else if (board->pressedAgain) {
                            Ov002_OpenActionMenu(&data_ov002_022d19bc, 0);
                        }
                    }
                }
                board->previous.raw = board->cursor.raw;
                board->pressedAgain = 0;
            } else if (!data_ov002_022d0e4c.inputState) {
                Ov002_HandleBoardKeys(board);
            }
        }
    }
    for (player = 0; player < 2; player++) {
        Ov002_UpdateHandView(&board->entries.hands[player]);
    }
    for (player = 0; player < 2; player++) {
        for (index = 0; index < 5; index++) {
            Ov002_UpdateBoardCard(&board->entries.extra[player][index]);
        }
        for (index = 0; index <= FIELD_SLOT; index++) {
            Ov002_UpdateBoardCard(&board->entries.field[player][index]);
        }
    }
    for (player = 0; player < 2; player++) {
        for (index = 0; index < 4; index++) {
            Ov002_UpdatePileView(&board->entries.piles[player][index]);
        }
    }
    if (board->previewTicks) {
        board->previewTicks--;
        if (board->previewTicks == 0 && data_ov002_022d0e4c.cardText) {
            Ov002_SetCardTextView(0);
        }
    }
    board->tick++;
    if (board->timer5C0) {
        board->timer5C0--;
    }
    if (board->timer5E8 > 0) {
        board->timer5E8--;
    }
    if (board->timer5E8 < 0) {
        board->timer5E8++;
    }
    if (board->arrowState == ARROW_AIM && board->arrowProgress < ARROW_TURN_END) {
        board->arrowProgress += 0x10;
    }
    if (board->arrowState == ARROW_LAUNCH && board->arrowProgress < ARROW_MOVE_END) {
        board->arrowProgress += 0x10;
    }
    if (data_ov002_022d0e4c.inputState == 2 && data_ov002_022d10dc.choice) {
        Ov002_ShowCardTextForId(&data_ov002_022d1a84, data_ov002_022d10dc.choice);
        return;
    }
    card = Ov002_FetchBoardCardEntry(&board->entries, board->cursor.location.player,
            board->cursor.location.area, board->cursor.location.index);
    if (card && card->active) {
        flags.location = card->location;
        if (flags.location.faceUp ||
                ((DUEL_INFO.localPlayer == flags.location.player &&
                flags.location.area != DECK) || TURN.duelKind == 3)) {
            Ov002_ShowCardTextForId(&data_ov002_022d1a84, card->cardId);
            return;
        }
        Ov002_ShowCardTextForId(&data_ov002_022d1a84, 0);
        return;
    }
    Ov002_ShowCardTextForId(&data_ov002_022d1a84, -1);
}
