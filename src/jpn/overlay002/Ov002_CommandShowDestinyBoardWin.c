#include "../game/ov002_command.h"

extern const int gOv002_DestinyBoardCardIds[];
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowDestinyBoardWin(void) {
    int winner = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        Ov002Player *bank = &DUEL.players[winner & 1];
        int i;
        for (i = 0; i < 5; i++) {
            int id = gOv002_DestinyBoardCardIds[i];
            int j;
            Ov002Slot *entry = &bank->slots[5];
            for (j = 5; j < 10; j++, entry++) {
                if (id == entry->card.id) {
                    Ov002_StartScreenCommand(0x3b, winner, j, (unsigned short)((i & 0xff) | 0x100));
                    break;
                }
            }
        }
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x3b) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
