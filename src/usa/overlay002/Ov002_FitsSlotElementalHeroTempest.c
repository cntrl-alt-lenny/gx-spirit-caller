#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsSlotOwnMonsterByOwnerOrLink(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation);

/* With targets[1] set the monster test is used. Otherwise: an own card other than the source that
 * can go to the Graveyard and still leaves a monster passing that test. */
int Ov002_FitsSlotElementalHeroTempest(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *slots;
    unsigned int row;
    int offset;
    if (effect->targets[1] != 0) {
        return Ov002_FitsSlotOwnMonsterByOwnerOrLink(effect, player, slot);
    }
    if (effect->player != player) return 0;
    offset = slot * sizeof(Ov002Slot);
    row = (player & 1) * sizeof(Ov002Player);
    slots = (Ov002Slot *)(row + (unsigned int)&DUEL + 0x30);
    if (((Ov002Slot *)((char *)slots + offset))->card.id == 0) return 0;
    if (COPY(((Ov002Slot *)((char *)slots + offset))->card) == effect->copy) return 0;
    if (Ov002_CanSlotGoToGrave(player, slot) == 0) return 0;
    return Ov002_CountSlotsWhereExcept(effect, Ov002_FitsSlotOwnMonsterByOwnerOrLink,
            (u16)((u8)player | ((u8)slot << 8))) != 0;
}
