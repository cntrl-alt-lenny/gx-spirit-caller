#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_FitsSlotTakeControlTarget(void *effect, int player, int slot);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_SlotHasAttribute(int player, int, int bit);

int Ov002_FitsSlotTakeControlByAttribute(Ov002Effect *effect, int player, int slot) {
    u16 faceUp;

    if (Ov002_FitsSlotTakeControlTarget(effect, player, slot) == 0) {
        return 0;
    }
    faceUp = *(u16 *)((char *)data_ov002_022cf0c4 + (player & 1) * (int)sizeof(Ov002Player) + slot *
            (int)sizeof(Ov002Slot));

    if (faceUp == 0) {
        return 0;
    }
    return Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(effect->id)) != 0;
}
