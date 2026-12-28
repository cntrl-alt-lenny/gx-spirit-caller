#include "../game/ov002_command.h"
#include "game/ov002_screen.h"

extern Ov002CardWord gOv002_MovingCard;

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern int Ov002_MoveDeckTopToHand(int player);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_SetPlayerFlag(int player, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, ...);
extern int Ov002_IsScreenCommandBusy(int screen);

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
        /* Phase 7 is set before the first turn: a draw without a reason leaves out 0x3f. */
        if (DUEL.phase == 7 && hasReason == 0) {
            return;
        }
        Ov002_StartScreenCommand(0x3f, player, COMMAND.b, hasReason);
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x3f)) {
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
            Ov002_SetPlayerFlag(player, 2, 1);
        }
        COMMAND_QUEUE.active = 0;
        break;
    }
}
