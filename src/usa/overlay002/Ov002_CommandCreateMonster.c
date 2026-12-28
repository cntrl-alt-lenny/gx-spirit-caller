#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern int Ov002_TakeNextCardIndex(int player);
extern void Ov002_InitMonsterSlot(
        int player, int slot, const Ov002CardWord *card, int value, int active);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandCreateMonster(void) {
    int side = COMMAND_PLAYER;
    int flags = (u8)(COMMAND.a >> 8);
    int slot = (flags & 0xf0) >> 4;
    int faceUp = flags & 1;
    int battlePosition = (flags & 2) >> 1;
    int cardId = COMMAND.b;
    int owner = side;

    switch (COMMAND_QUEUE.step) {
    case 0: {
        u16 packed;
        switch (cardId) {
        case OJAMA_TOKEN_1670:
        case OJAMA_TOKEN_1671:
        case OJAMA_TOKEN_1672:
            owner = 1 - side;
            break;
        }
        Ov002CardWord bits = {0};
        bits.id = cardId;
        bits.player = owner;
        bits.index = Ov002_TakeNextCardIndex(owner);
        DUEL.records[bits.index * 2 + bits.player].id = cardId;
        Ov002_InitMonsterSlot(side, slot, &bits, battlePosition, faceUp);
        SLOT(side, slot).flags |= 0x200000;
        SLOT(side, slot).flags |= 0x10;
        packed = (side & 1) | ((slot & 31) << 1) | ((faceUp & 1) << 14) |
                 ((battlePosition & 1) << 15);
        Ov002CardWord *card = &SLOT(side, slot).card;
        Ov002_StartScreenCommand(0x1b, packed, cardId, card->index * 2 + card->player);
        COMMAND_QUEUE.step++;
        break;
    }
    case 1: {
        Ov002CardWord *x = &SLOT(side, slot).card;
        u16 packed;
        packed = (side & 1) | ((slot & 31) << 1) | ((faceUp & 1) << 14) |
                 ((battlePosition & 1) << 15);
        Ov002_StartScreenCommand(0x34, packed, x->index * 2 + x->player, 0);
        COMMAND_QUEUE.step++;
        break;
    }
    case 2:
        if (Ov002_IsScreenCommandBusy(0x34) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
