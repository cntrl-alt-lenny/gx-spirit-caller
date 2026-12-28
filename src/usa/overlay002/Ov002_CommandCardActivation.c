#include "../game/ov002_command.h"

extern unsigned int Ov002_FindCard(unsigned int copy);
extern void Ov002_MoveGraveCopyToEnd(int player, int copy);
extern void Ov002_MoveRemovedCopyToEnd(int player, u16 copy);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandCardActivation(void) {
    int player = COMMAND_PLAYER;
    int area, cardId, copy;

    copy = COMMAND.c;
    area = COMMAND.a;
    cardId = COMMAND.b;
    int location = Ov002_FindCard(copy);
    int index = -1;
    if ((location & 0xff) == player && (((int)(u16)location >> 8) & 0xff) == area) {
        index = (u16)((unsigned int)location >> 16);
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE && index >= 0 && index != DUEL.players[player & 1].graveCount - 1) {
            Ov002_MoveGraveCopyToEnd(player, (u16)copy);
            Ov002_StartScreenCommand(0x16, player, area, copy);
        }
        if (area == REMOVED && index >= 0 && index != DUEL.players[player & 1].removedCount - 1) {
            Ov002_MoveRemovedCopyToEnd(player, (u16)copy);
            Ov002_StartScreenCommand(0x16, player, area, copy);
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        Ov002_StartScreenCommand(0x43, player, cardId, 0);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x43) != 0) {
            return;
        }
        if (index < 0 || (area <= FIELD_SLOT && Ov002_GetRawCardIdAt(player, area, index) == 0)) {
            u16 packed = player & 1;
            packed |= 0x20;
            Ov002_StartScreenCommand(0x20, packed, cardId, copy);
        } else {
            Ov002_StartScreenCommand(0x20,
                    (u16)((player & 1) | ((area & 31) << 1) | ((index & 255) << 6)), cardId, copy);
        }
        COMMAND_QUEUE.step++;
        break;
    case 3:
        if (Ov002_IsScreenCommandBusy(0x20) != 0) {
            return;
        }
        if (DUEL.phase == MAIN_PHASE_1) {
            SLOT(DUEL.turnPlayer, PLAYER_EFFECTS).flags |= 0x100000;
        }
        COMMAND_QUEUE.active = 0;
        break;
    }
}
