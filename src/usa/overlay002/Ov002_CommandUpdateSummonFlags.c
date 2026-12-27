#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern int data_ov002_022cd65c[];
extern int Card_IsToken(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void func_ov002_021b0b54(int id);
extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

/* Apply summon flags and clear the pending summon bit. */
void Ov002_CommandUpdateSummonFlags(void) {
    int player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    int slot = COMMAND.a;
    int side;
    int summonFlags = COMMAND.b;
    int count = COMMAND.c;
    Ov002CardWord *card = &SLOT(player, slot).card;

    side = player;
    if ((summonFlags & 1) && (summonFlags & 4)) {
        switch (card->id) {
        case LAVA_GOLEM:
        case OJAMA_TOKEN_1670:
        case OJAMA_TOKEN_1671:
        case OJAMA_TOKEN_1672:
        case 0x1a92:
            side = 1 - player;
            break;
        }
    }
    if (summonFlags & 1) {
        card->marked = 1;
        if (side == data_ov002_022cd65c[1]) {
            DUEL.records[card->index * 2 + card->player].known = 1;
            func_ov002_021b0b54(card->id);
        }
    }
    if (summonFlags & 4) {
        SLOT(player, slot).flags |= 0x40010;
        if (side == data_ov002_022cd65c[1]) {
            Ov002_AddToDuelRecord(0x19, 1);
            if (SLOT(player, slot).faceUp == 0) {
                Ov002_AddToDuelRecord(0x1c, 1);
            }
            if (Card_IsToken(card->id)) {
                Ov002_AddToDuelRecord(0x17, 1);
            }
        }
    } else {
        if (summonFlags & 1) {
            if (side == data_ov002_022cd65c[1]) {
                Ov002_AddToDuelRecord(0x16, 1);
            }
            SLOT(player, slot).flags |= 0x20000;
        } else {
            if (side == data_ov002_022cd65c[1]) {
                Ov002_AddToDuelRecord(0x15, 1);
            }
            SLOT(player, slot).flags |= 0x10000;
        }
        if (side == data_ov002_022cd65c[1] && count) {
            Ov002_AddToDuelRecord(0x18, 1);
        }
    }
    Ov002_WriteSlotFlag(player, slot, 2, 0);
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
