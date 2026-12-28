struct Ov002BoardMarkers;
struct Ov002ButtonPanel;
#include "../game/ov002_view.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_dialog.h"

extern Ov002Dialog gOv002_Dialog;
extern struct { char pad[0x20]; int dirty; } gOv002_CardInfo;
extern struct { char pad[0xec]; u16 id; } data_ov002_022d1830;
extern void Touch_GetPoint(int *, int *);
extern unsigned int Touch_IsPressed(void), Touch_IsReleased(void), Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Ov002_IsWaitingForPlayer(int idx);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_UpdateBoardCard(Ov002BoardCard *card);
extern void Ov002_UpdateHandView(Ov002HandView *hand);
extern void Ov002_UpdatePileView(Ov002PileView *pile);
extern int Ov002_DoesDialogCaptureInput(Ov002Dialog *dialog);
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern int Ov002_SelectBoardByTouch(struct Ov002BoardMarkers *self, int x, int y);
extern void Ov002_HandleBoardKeys(struct Ov002BoardMarkers *board);
extern int Ov002_CanPickCursorCard(struct Ov002BoardMarkers *self);
/* This caller passes board to both helpers, which ignore it. */
extern void Ov002_LoadOpponentWaitIcon(struct Ov002BoardView *unusedBoard);
extern int Ov002_CanTouchBoard(Ov002BoardMarkers *board);
extern void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, u16 active);
extern int Ov002_OpenActionMenu(Ov002ActionMenu *self, int selectFirst);
extern void Ov002_ConfirmFieldSelection(Ov002ActionMenu *menu);
extern void Ov002_PressActionButton(Ov002ActionMenu *menu, int button);
extern void Ov002_ShowCardTextForId(Ov002CardText *view, int cardId);

void Ov002_UpdateBoard(Ov002BoardView *board) {
    int player, index;
    int x, y, releaseX, releaseY;
    Ov002Selection previous, flags;
    int changed, hit;
    Ov002BoardCard *card;

    board->missedTouch = 0;
    if (Ov002_IsWaitingForPlayer(DUEL_INFO.localPlayer ^ 1)) {
        board->opponentWait++;
        if (board->opponentWait == 30) {
            Ov002_SetActionMenuActive(&gOv002_ActionMenu, 1);
            Ov002_LoadOpponentWaitIcon(board);
        }
    } else {
        if (board->opponentWait != 0 && !Ov002_IsWaitingForPlayer(DUEL_INFO.localPlayer) &&
                gOv002_ActionMenu.active != 0) {
            if (gOv002_DuelScene.cardText) {
                Ov002_SetCardTextView(0);
            }
            Ov002_SetActionMenuActive(&gOv002_ActionMenu, 0);
        }
        board->opponentWait = 0;
    }
    switch (gOv002_DuelScene.inputDelay > 0) {
    case 0:
        if ((Ov002_IsWaitingForPlayer(DUEL_INFO.localPlayer) || board->opponentWait >= 15) &&
                !Ov002_DoesDialogCaptureInput(&gOv002_Dialog)) {
            if (Touch_IsHeld()) {
                if (Ov002_CanTouchBoard(&board->markers) || gOv002_Dialog.active) {
                    changed = gOv002_DuelScene.inputState != 0;
                    gOv002_DuelScene.inputState = 0;
                    Touch_GetPoint(&x, &y);
                    previous.raw = board->cursor.raw;
                    hit = Ov002_SelectBoardByTouch(&board->markers, x, y);
                    if (changed ||
                            previous.location.player != board->cursor.location.player ||
                                    previous.location.area != board->cursor.location.area ||
                                    previous.location.index != board->cursor.location.index) {
                        gOv002_CardInfo.dirty = 1;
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
                                switch (gOv002_ActionMenu.actions[0]) {
                                case 0:
                                case 1:
                                    Ov002_PressActionButton(&gOv002_ActionMenu, 0);
                                    break;
                                }
                            }
                        }
                        board->previous.raw = board->cursor.raw;
                    }
                }
            } else if (Touch_IsReleased()) {
                if (Ov002_CanTouchBoard(&board->markers)) {
                    Touch_GetPoint(&releaseX, &releaseY);
                    if (Ov002_SelectBoardByTouch(&board->markers, releaseX, releaseY) &&
                            gOv002_ActionMenu.active &&
                            board->previous.raw == board->cursor.raw) {
                        if (Ov002_CanPickCursorCard(&board->markers)) {
                            Ov002_ConfirmFieldSelection(&gOv002_ActionMenu);
                        } else if (board->pressedAgain) {
                            Ov002_OpenActionMenu(&gOv002_ActionMenu, 0);
                        }
                    }
                }
                board->previous.raw = board->cursor.raw;
                board->pressedAgain = 0;
            } else if (!gOv002_DuelScene.inputState) {
                Ov002_HandleBoardKeys(&board->markers);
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
        if (board->previewTicks == 0 && gOv002_DuelScene.cardText) {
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
    if (gOv002_DuelScene.inputState == 2 && gOv002_Dialog.choice) {
        Ov002_ShowCardTextForId(&gOv002_CardTextView, gOv002_Dialog.choice);
        return;
    }
    card = Ov002_FetchBoardCardEntry(&board->entries, board->cursor.location.player,
            board->cursor.location.area, board->cursor.location.index);
    if (card && card->active) {
        flags.location = card->location;
        if (flags.location.faceUp ||
                ((DUEL_INFO.localPlayer == flags.location.player &&
                flags.location.area != DECK) || TURN.duelKind == 3)) {
            Ov002_ShowCardTextForId(&gOv002_CardTextView, card->cardId);
            return;
        }
        Ov002_ShowCardTextForId(&gOv002_CardTextView, 0);
        return;
    }
    Ov002_ShowCardTextForId(&gOv002_CardTextView, -1);
}
