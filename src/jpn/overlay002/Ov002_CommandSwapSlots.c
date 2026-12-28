#include "../game/ov002_command.h"
#include "game/ov002_screen.h"
#include "../game/ov002_records.h"

/* Byte indexing keeps the original order of the slot address calculations. */
#define SLOT_ADDRESS(player, slot)                                                                 \
    ((char *)&DUEL + ((player) & 1) * (int)sizeof(Ov002Player) + 0x30 +                            \
            (slot) * (int)sizeof(Ov002Slot))

extern char gOv002_Duel_SlotFlags[], gOv002_Duel_BattlePosition[], gOv002_Duel_SlotActive[];
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_RetargetSlotLinks(int oldSource, u16 newSource);
extern int Ov002_StartScreenCommand(int command, int value0, int value1, int value2);
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);
static inline void CopySlot(const Ov002Slot *source, Ov002Slot *destination) {
    Ov002_CopyDuelBytes(destination, source, sizeof(Ov002Slot));
}

/* Swap the cards of two slots. A and B are the slots: player in the low byte, slot above. */
void Ov002_CommandSwapSlots(void) {
    int firstPlayer = COMMAND.a & 0xff;
    int firstSlot = (COMMAND.a >> 8) & 0xff;
    int secondPlayer = COMMAND.b & 0xff;
    int secondSlot = (COMMAND.b >> 8) & 0xff;
    Ov002Slot secondCopy;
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
        CopySlot((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot), &secondCopy);
        CopySlot((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot),
                (Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot));
        CopySlot(&secondCopy, (Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot));
        *(u32 *)(gOv002_Duel_SlotFlags + (firstPlayer & 1) * (int)sizeof(Ov002Player) +
                 firstSlot * (int)sizeof(Ov002Slot)) &= ~SLOT_POSITION_CHANGE_BLOCKED;
        *(u32 *)(gOv002_Duel_SlotFlags + (secondPlayer & 1) * (int)sizeof(Ov002Player) +
                 secondSlot * (int)sizeof(Ov002Slot)) &= ~SLOT_POSITION_CHANGE_BLOCKED;
        /* Swap the links by way of the second slot with its player raised by 2. */
        Ov002_RetargetSlotLinks((u16)((u8)firstPlayer | ((u8)firstSlot << 8)),
                (u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)));
        Ov002_RetargetSlotLinks((u16)((u8)secondPlayer | ((u8)secondSlot << 8)),
                (u16)((u8)firstPlayer | ((u8)firstSlot << 8)));
        Ov002_RetargetSlotLinks((u16)((u8)(secondPlayer + 2) | ((u8)secondSlot << 8)),
                (u16)((u8)secondPlayer | ((u8)secondSlot << 8)));
        /* Hide both cards while the screen moves them. */
        COMMAND.c = ((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot))->card.id;
        COMMAND_QUEUE.card.id = ((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot))->card.id;
        ((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot))->card.id = 0;
        ((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot))->card.id = 0;
        COMMAND_QUEUE.step++;
        return;
    case 1:
        if (firstSlot <= LAST_MONSTER_SLOT && secondSlot <= LAST_MONSTER_SLOT) {
            Ov002_AddToDuelRecord(0x2d, 1);
        }
        from.player = (u16)firstPlayer;
        from.area = (u16)firstSlot;
        from.index = 0;
        from.battlePosition =
                *(u16 *)(gOv002_Duel_BattlePosition + (firstPlayer & 1) * (int)sizeof(Ov002Player) +
                         firstSlot * (int)sizeof(Ov002Slot));
        from.faceUp = *(u16 *)(gOv002_Duel_SlotActive + (firstPlayer & 1) * (int)sizeof(Ov002Player) +
                               firstSlot * (int)sizeof(Ov002Slot));
        to.player = (u16)secondPlayer;
        to.area = (u16)secondSlot;
        to.index = 0;
        to.battlePosition =
                *(u16 *)(gOv002_Duel_BattlePosition + (secondPlayer & 1) * (int)sizeof(Ov002Player) +
                         secondSlot * (int)sizeof(Ov002Slot));
        to.faceUp = *(u16 *)(gOv002_Duel_SlotActive + (secondPlayer & 1) * (int)sizeof(Ov002Player) +
                             secondSlot * (int)sizeof(Ov002Slot));
        Ov002_StartScreenCommand(SCREEN_SWAP_CARDS, 0, *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        return;
    case 2:
        ((Ov002Slot *)SLOT_ADDRESS(firstPlayer, firstSlot))->card.id = COMMAND.c;
        ((Ov002Slot *)SLOT_ADDRESS(secondPlayer, secondSlot))->card.id = COMMAND_QUEUE.card.id;
        break;
    }
    COMMAND_QUEUE.active = 0;
}
