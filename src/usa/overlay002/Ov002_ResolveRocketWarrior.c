#include "../game/ov002_chain.h"

extern char gOv002_Battle[];
extern char gOv002_BattleSides_CardCopy[];
extern char gOv002_Duel_SlotActive[];
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effect, int kind, u16 value);

/* gOv002_Battle is read by offset: 0 player, 4 other, 0x20 otherSlot. Marks the card in the
 * other side's battle slot if it is the copy in battle record 1 - player. */
int Ov002_ResolveRocketWarrior(Ov002Effect *effect) {
    int other = *(int *)(gOv002_Battle + 4);
    int offset = (other & 1) * (int)sizeof(Ov002Player);
    int player = *(int *)(gOv002_Battle + 0);
    int slot = *(int *)(gOv002_Battle + 0x20);
    char *record = (char *)&DUEL + offset;
    Ov002CardWord *card = (Ov002CardWord *)(record + 0x30 + slot * sizeof(Ov002Slot));

    if (*(int *)(gOv002_BattleSides_CardCopy + (1 - player) * 0x38) ==
            card->index * 2 + card->player) {
        if (*(u16 *)(gOv002_Duel_SlotActive + offset + slot * sizeof(Ov002Slot)) != 0) {
            Ov002_QueueAddSlotEffect(other, slot, effect->id, 2, 0);
        }
    }
    return 0;
}
