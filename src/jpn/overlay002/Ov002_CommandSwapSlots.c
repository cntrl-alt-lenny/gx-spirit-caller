#include "../game/ov002_command.h"

typedef struct {
    u32 pad0 : 21;
    u32 positionChangeBlocked : 1;
    u32 pad22 : 10;
} SlotFlags;

/* Byte indexing keeps the original order of the slot address calculations. */
#define SLOT_ADDRESS(player, slot)                                                                 \
    ((char *)&DUEL + ((player) & 1) * (int)sizeof(Ov002Player) + 0x30 +                            \
            (slot) * (int)sizeof(Ov002Slot))

extern char data_ov002_022cf0cc[], data_ov002_022cf0c2[], data_ov002_022cf0c4[];
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_RetargetSlotLinks(int oldSource, u16 newSource);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern void Ov002_CopyDuelBytes(int destination, int source, int size);
static inline void copyEntry(const Ov002Slot *src, Ov002Slot *dst) {
    Ov002_CopyDuelBytes((int)dst, (int)src, sizeof(Ov002Slot));
}

void Ov002_CommandSwapSlots(void) {
    int firstPlayer = COMMAND.a & 0xff;
    int firstSlot = (COMMAND.a >> 8) & 0xff;
    int secondPlayer = COMMAND.b & 0xff;
    int secondSlot = (COMMAND.b >> 8) & 0xff;
    Ov002Slot tmp;
    Ov002CardLocation from, to;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (!((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot))->card.id) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        if (!((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot))->card.id) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        copyEntry((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot), &tmp);
        copyEntry((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot),
                (Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot));
        copyEntry(&tmp, (Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot));
        ((SlotFlags *)(data_ov002_022cf0cc + (firstPlayer & 1) * (int)sizeof(Ov002Player) +
                       firstSlot * (int)sizeof(Ov002Slot)))
                ->positionChangeBlocked = 0;
        ((SlotFlags *)(data_ov002_022cf0cc + (secondPlayer & 1) * (int)sizeof(Ov002Player) +
                       secondSlot * (int)sizeof(Ov002Slot)))
                ->positionChangeBlocked = 0;
        Ov002_RetargetSlotLinks((u16)((u8)firstPlayer | ((u8)firstSlot << 8)),
                (u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)));
        Ov002_RetargetSlotLinks((u16)((u8)secondPlayer | ((u8)secondSlot << 8)),
                (u16)((u8)firstPlayer | ((u8)firstSlot << 8)));
        Ov002_RetargetSlotLinks((u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)),
                (u16)((u8)secondPlayer | ((u8)secondSlot << 8)));
        COMMAND.c = ((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot))->card.id;
        COMMAND_QUEUE.card.id = ((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot))->card.id;
        ((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot))->card.id = 0;
        ((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot))->card.id = 0;
        COMMAND_QUEUE.step++;
        return;
    case 1:
        if (firstSlot <= 4 && secondSlot <= 4) {
            Ov002_AddToDuelRecord(0x2d, 1);
        }
        from.player = (u16)firstPlayer;
        from.area = (u16)firstSlot;
        from.index = 0;
        from.battlePosition =
                *(u16 *)(data_ov002_022cf0c2 + (firstPlayer & 1) * (int)sizeof(Ov002Player) +
                         firstSlot * (int)sizeof(Ov002Slot));
        from.faceUp = *(u16 *)(data_ov002_022cf0c4 + (firstPlayer & 1) * (int)sizeof(Ov002Player) +
                               firstSlot * (int)sizeof(Ov002Slot));
        to.player = (u16)secondPlayer;
        to.area = (u16)secondSlot;
        to.index = 0;
        to.battlePosition =
                *(u16 *)(data_ov002_022cf0c2 + (secondPlayer & 1) * (int)sizeof(Ov002Player) +
                         secondSlot * (int)sizeof(Ov002Slot));
        to.faceUp = *(u16 *)(data_ov002_022cf0c4 + (secondPlayer & 1) * (int)sizeof(Ov002Player) +
                             secondSlot * (int)sizeof(Ov002Slot));
        Ov002_StartScreenCommand(0x19, 0, *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        return;
    case 2:
        ((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot))->card.id = COMMAND.c;
        ((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot))->card.id = COMMAND_QUEUE.card.id;
        break;
    }
    COMMAND_QUEUE.active = 0;
}
