#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern unsigned char data_ov002_022cd65c[];

extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_RemoveLinksBySource(int index, u16 source, int removeAll);
extern void Ov002_ClearFaceDownEffects(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandChangePosition(void) {
    int player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    int slot = COMMAND.a;
    int slotPair;
    int toggleFace = COMMAND.b;
    Ov002Slot *entry = &SLOT(player, slot);
    int noSource = COMMAND.c;

    if ((u16)entry->card.id == 0) {
        COMMAND_QUEUE.active = 0;
        return;
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (noSource != 0 && toggleFace == 0) {
            Ov002_StartScreenCommand(0x46, player, 1 - entry->battlePosition, 0);
        }
        (COMMAND_QUEUE.step)++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x46) != 0) {
            return;
        }
        if (noSource != 0 && toggleFace != 0) {
            Ov002_WriteSlotFlag(player, slot, 2, 1);
        }
        {
            int faceUp = toggleFace ^ entry->faceUp;
            int battlePosition = 1 - entry->battlePosition;
            int flag = (noSource == 0 && toggleFace != 0) ? 1 : 0;
            Ov002_StartScreenCommand(0x1a,
                    (u16)((player & 1) | ((slot & 31) << 1) | ((faceUp & 1) << 14) |
                            ((battlePosition & 1) << 15)),
                    flag, 0);
        }
        (COMMAND_QUEUE.step)++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x1a) != 0) {
            return;
        }
        entry->battlePosition = !entry->battlePosition;
        entry->faceUp = toggleFace ^ entry->faceUp;
        if (entry->faceUp == 0 && toggleFace != 0) {
            Ov002_ClearFaceDownEffects(player, slot);
            if (player == *(int *)(data_ov002_022cd65c + 4)) {
                Ov002_AddToDuelRecord(0x1c, 1);
            }
        }
        if (entry->battlePosition != 0 && Ov002_GetSlotCardId(player, slot) == THE_UNHAPPY_GIRL) {
            int i, j;
            slotPair = (unsigned char)player | ((unsigned char)slot << 8);
            for (i = 0; i < 2; i++) {
                for (j = 0; j <= 4; j++) {
                    Ov002_RemoveLinksBySource(SLOT(i, j).chain, slotPair, 1);
                }
            }
        }
        if (DUEL.phase == MAIN_PHASE_1) {
            SLOT(DUEL.turnPlayer, PLAYER_EFFECTS).flags |= 0x100000;
        }
        if (toggleFace != 0) {
            Ov002_WriteSlotFlag(player, slot, 0x13, entry->faceUp);
            SLOT(player, slot).flags |= 0x100;
        }
        Ov002_StartScreenCommand(0x24, 0, 0, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
