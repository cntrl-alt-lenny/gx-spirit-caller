#include "../game/ov002_command.h"

extern char data_ov002_022cf09c[], data_ov002_022cf0ac[], data_ov002_022cf098[];

#define DECK_COUNT(row) (*(int *)(data_ov002_022cf09c + (row)))
#define FAILED_DRAW(row) (*(int *)(data_ov002_022cf0ac + (row)))
#define HAND_COUNT(row) (*(int *)(data_ov002_022cf098 + (row)))
extern int data_ov002_022cf088;

extern void Ov002_CopyCardWord(int *dst, const int *src);
extern int func_ov002_021ba40c(int player);
extern int func_ov002_021c97ac(int player, int area, int index);
extern void Ov002_SetPlayerFlag(int player, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, ...);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Check the deck again after waiting for the screen, before each draw. */
void Ov002_CommandDrawCards(void) {
    int player, drawReason, playerOffset;
    Ov002CardLocation from, to;

    player = COMMAND_PLAYER;
    drawReason = COMMAND.a;
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (COMMAND.b == 0) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        playerOffset = (player & 1) * (int)sizeof(Ov002Player);
        if (DECK_COUNT(playerOffset) == 0) {
            FAILED_DRAW(playerOffset) = 1;
            COMMAND_QUEUE.active = 0;
            return;
        }
        COMMAND_QUEUE.step++;
        if (DUEL.phase == 7 && drawReason == 0) {
            return;
        }
        Ov002_StartScreenCommand(0x3f, player, COMMAND.b, drawReason);
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x3f)) {
            return;
        }
        playerOffset = (player & 1) * (int)sizeof(Ov002Player);
        if (DECK_COUNT(playerOffset) == 0) {
            FAILED_DRAW(playerOffset) = 1;
            COMMAND_QUEUE.active = 0;
            return;
        }
        Ov002_CopyCardWord(&data_ov002_022cf088,
                (int *)&((Ov002Player *)((char *)&DUEL + playerOffset))->deck[0]);
        func_ov002_021ba40c(player);
        from.player = (u16)player;
        to.player = (u16)player;
        from.area = DECK;
        to.area = HAND;
        from.index = 0;
        to.index = (u16)(HAND_COUNT(playerOffset) - 1);
        to.battlePosition = 0;
        from.battlePosition = 0;
        from.faceUp = 0;
        to.faceUp = (u16)func_ov002_021c97ac(to.player, to.area, to.index);
        Ov002_StartScreenCommand(0x18, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from, *(u16 *)&to);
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
