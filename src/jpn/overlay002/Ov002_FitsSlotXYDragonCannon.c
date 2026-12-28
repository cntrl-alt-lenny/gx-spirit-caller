#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_IsTrapMonster(int player, int slot);

/* An opposing face-up Spell or Trap card, trap monsters included, that can be targeted and
 * destroyed. */
int Ov002_FitsSlotXYDragonCannon(Ov002Effect *effect, int player, int slot) {
    int row = PLAYER_OFFSET(player);
    int offset = SLOT_OFFSET(slot);
    char *base = (char *)&DUEL + row;
    char *cards = base + 0x30;
    Ov002CardWord *card = (Ov002CardWord *)(cards + offset);
    if (card->id == 0)
        return 0;
    if (player == effect->player)
        return 0;
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0)
            return 0;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + row + offset) == 0)
        return 0;
    if (Ov002_CanTargetSlot(effect, player, slot) == 0)
        return 0;
    return Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
