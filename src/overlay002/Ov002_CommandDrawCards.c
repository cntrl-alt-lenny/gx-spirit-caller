#include "game/ov002_card_word.h"
#include "game/ov002_command.h"
#include "game/ov002_screen.h"
#include "game/ov002_buttons.h"
#include "game/ov002_piles.h"
#include "game/ov002_queue_moves.h"
#include "game/ov002_slot_stats.h"

#include "game/ov002_screen_command.h"

/* a is 1 for a draw with a reason, else 0; b counts the cards still to draw. The Deck is checked
 * again after waiting for the screen, before each draw. */
void Ov002_CommandDrawCards(void) {
    int player, hasReason;
    Ov002CardLocation from, to;

    player = COMMAND_PLAYER;
    hasReason = COMMAND.a;
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (COMMAND.b == 0) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        if (DUEL.players[player & 1].deckCount == 0) {
            DUEL.players[player & 1].failedDraw = 1;
            COMMAND_QUEUE.active = 0;
            return;
        }
        COMMAND_QUEUE.step++;
        /* No phase is set before the first turn: a draw without a reason sends no notice. */
        if (DUEL.phase == PHASE_BAR_NONE && hasReason == 0) {
            return;
        }
        Ov002_StartScreenCommand(SCREEN_NOTICE_DRAW, player, COMMAND.b, hasReason);
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_NOTICE_DRAW)) {
            return;
        }
        if (DUEL.players[player & 1].deckCount == 0) {
            DUEL.players[player & 1].failedDraw = 1;
            COMMAND_QUEUE.active = 0;
            return;
        }
        Ov002_CopyCardWord(&gOv002_MovingCard, &DUEL.players[player & 1].deck[0]);
        Ov002_MoveDeckTopToHand(player);
        from.player = (u16)player;
        to.player = (u16)player;
        from.area = DECK;
        to.area = HAND;
        from.index = 0;
        to.index = (u16)(DUEL.players[player & 1].handCount - 1);
        to.battlePosition = 0;
        from.battlePosition = 0;
        from.faceUp = 0;
        to.faceUp = (u16)Ov002_IsCardVisible(to.player, to.area, to.index);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from,
                *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (--COMMAND.b) {
            COMMAND_QUEUE.step--;
            return;
        }
        if ((DUEL.flags >> 2) & 1) {
            Ov002_SetPlayerFlag(player, PLAYER_HAND_SHOWN_BIT, 1);
        }
        COMMAND_QUEUE.active = 0;
        break;
    }
}
