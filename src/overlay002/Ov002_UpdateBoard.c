#include "game/ov002_board_selection.h"
#include "game/ov002_card_info.h"
#include "game/ov002_request.h"
#include "game/scene2d.h"

struct Ov002BoardMarkers;
struct Ov002ButtonPanel;
#include "game/ov002_view.h"
#include "game/ov002_turn.h"
#include "game/ov002_dialog.h"

extern int Touch_IsPressedTwice(void);
struct SoundEntry;

/* One step of the board: first the icon for waiting on the opponent (after 30 steps), then touch or
 * keys when it is the local player's choice, then the hands, cards, piles and timers. Last it shows
 * the text of the card under the cursor, if this player may see it. */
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
    /* A switch, not an if: the build depends on it. */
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
                        gOv002_BoardView_MarkersBase.relations[0][0] = 0xffff;
                        if (Touch_IsPressed()) {
                            Sound_PlayEffect(SOUND_CURSOR, -1, 0, 3);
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
        for (index = 0; index < MONSTER_SLOTS; index++) {
            Ov002_UpdateBoardCard(&board->entries.extra[player][index]);
        }
        for (index = 0; index <= FIELD_SLOT; index++) {
            Ov002_UpdateBoardCard(&board->entries.field[player][index]);
        }
    }
    for (player = 0; player < 2; player++) {
        for (index = 0; index < PILE_VIEWS; index++) {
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
    if (board->markFade) {
        board->markFade--;
    }
    if (board->linkTimer > 0) {
        board->linkTimer--;
    }
    if (board->linkTimer < 0) {
        board->linkTimer++;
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
                flags.location.area != DECK) || TURN.duelKind == PUZZLE_DUEL)) {
            Ov002_ShowCardTextForId(&gOv002_CardTextView, card->cardId);
            return;
        }
        Ov002_ShowCardTextForId(&gOv002_CardTextView, 0);
        return;
    }
    Ov002_ShowCardTextForId(&gOv002_CardTextView, -1);
}
