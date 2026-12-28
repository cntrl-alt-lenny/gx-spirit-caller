#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_FitsSlotTakeControlTarget(Ov002Effect *effect, int player, int slot);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);

/* A face-up control target that has the attribute of the effect's card. */
int Ov002_FitsSlotTakeControlByAttribute(Ov002Effect *effect, int player, int slot) {
    u16 faceUp;

    if (Ov002_FitsSlotTakeControlTarget(effect, player, slot) == 0) {
        return 0;
    }
    faceUp = ACTIVE(PLAYER_OFFSET(player), slot);

    if (faceUp == 0) {
        return 0;
    }
    return Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(effect->id)) != 0;
}
