#include "../game/ov002_command.h"

extern int Ov002_IsScreenCommandBusy(int screen);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandShowSummon(void) {
    int player;
    int slot, mode;

    player = COMMAND_PLAYER;
    slot = COMMAND.b;
    mode = COMMAND.c;
    switch (COMMAND_QUEUE.step) {
    case 0:
        COMMAND_QUEUE.step++;
    case 1:
        if (Ov002_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        if (mode == 2) {
            Ov002CardWord *card = &SLOT(player, slot).card;
            u32 faceUp = SLOT(player, slot).faceUp;
            u32 battlePosition = SLOT(player, slot).battlePosition;
            u16 packed = (player & 1) | ((slot & 31) << 1) | ((faceUp & 1) << 14) |
                         ((battlePosition & 1) << 15);
            Ov002_StartScreenCommand(0x34, packed, card->index * 2 + card->player, 0);
        } else {
            Ov002CardWord *card = &SLOT(player, slot).card;
            Ov002_StartScreenCommand(0x33, player, slot, card->index * 2 + card->player);
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(mode == 2 ? 0x34 : 0x33) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
