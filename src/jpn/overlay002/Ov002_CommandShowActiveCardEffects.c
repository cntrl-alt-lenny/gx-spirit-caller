#include "../game/ov002_command.h"

extern int Card_IsMonster(int id);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowActiveCardEffects(void) {
    int player = COMMAND_PLAYER;
    int cardId = COMMAND.a;
    int bothPlayers = COMMAND.b;
    int i, count, start, end, side;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(0x43, player, cardId, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x43) != 0) {
            return;
        }
        count = 0;
        if (Card_IsMonster(cardId) != 0) {
            start = 0;
            end = 4;
        } else {
            start = 5;
            end = 10;
        }
        for (side = 0; side < 2; side++) {
            if (bothPlayers != 0 || side == player) {
                for (i = start; i <= end; i++) {
                    if (cardId == SLOT(side, i).card.id &&
                            (SLOT(side, i).faceUp & ~((SLOT(side, i).flags >> 6) & 1) &
                                    ~(((SLOT(side, i).flags >> 1) | (SLOT(side, i).flags >> 2)) &
                                            1))) {
                        Ov002_StartScreenCommand(0x20, (u16)((side & 1) | ((i & 31) << 1)), cardId,
                                COPY(SLOT(side, i).card));
                        count++;
                    }
                }
            }
        }
        if (count == 0) {
            Ov002_StartScreenCommand(0x20, (player & 1) | 0x20, cardId, 0);
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x20) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
