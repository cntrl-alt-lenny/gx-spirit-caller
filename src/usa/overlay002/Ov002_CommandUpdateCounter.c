#include "../game/ov002_command.h"

extern int Card_GetSlotCounterLimit(int id);
extern int Ov002_FindCopyByCardId(int player, u32 cardId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* A can identify a slot or a card. A non-zero C supplies an explicit count. */
void Ov002_CommandUpdateCounter(void) {
    int player;
    int slotOrId;
    int increment;
    int amount;

    player = COMMAND_PLAYER;
    slotOrId = COMMAND.a;
    increment = COMMAND.b;
    amount = COMMAND.c;
    if (amount > 0) {
        if (COMMAND_QUEUE.step == 0) {
            int copy = Ov002_FindCopyByCardId(player, slotOrId);
            Ov002_StartScreenCommand(0x23, (u16)((u8)player | 0x1000), amount, copy);
            COMMAND_QUEUE.step++;
            return;
        }
        if (Ov002_IsScreenCommandBusy(0x23)) {
            return;
        }
    } else {
        int slot = slotOrId;
        int cardId = Ov002_GetSlotCardId(player, slot);

        if (cardId && Card_GetSlotCounterLimit(cardId)) {
            if (increment) {
                if (COMMAND_QUEUE.step == 0) {
                    u16 count = SLOT(player, slot).counter;
                    SLOT(player, slot).counter++;
                    Ov002CardWord *card = &SLOT(player, slot).card;
                    Ov002_StartScreenCommand(0x23, (u16)((u8)player | ((u8)slot << 8)), count + 1,
                            card->index * 2 + card->player);
                    COMMAND_QUEUE.step++;
                    return;
                }
                if (Ov002_IsScreenCommandBusy(0x23)) {
                    return;
                }
            } else {
                SLOT(player, slot).counter = 0;
            }
        }
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
