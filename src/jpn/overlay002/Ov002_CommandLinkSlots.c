#include "../game/ov002_command.h"

extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandLinkSlots(void) {
    int sourcePlayer = COMMAND.a & 1;
    int sourceSlot = COMMAND.a >> 8;
    int targetPlayer = COMMAND.b & 1;
    int targetSlot = COMMAND.b >> 8;
    int linkKind = COMMAND.c;

    if (COMMAND_QUEUE.step == 0) {
        Ov002Player *player = &DUEL.players[sourcePlayer & 1];
        COMMAND_QUEUE.step++;
        Ov002CardWord *card = &player->slots[sourceSlot].card;
        Ov002_StartScreenCommand(0x22, (u16)((u8)sourcePlayer | ((u8)sourceSlot << 8)),
                (u16)((u8)targetPlayer | ((u8)targetSlot << 8)), card->index * 2 + card->player);
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x22) != 0) {
        return;
    }
    Ov002_AppendSlotEffect(targetPlayer, targetSlot, linkKind, COMMAND.a, 0);
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
