#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanChangeControl(int player, int slot, int cardId);

/* An opposing face-up monster, not the attacker, that can be targeted, taken over and is not
 * immune. */
int Ov002_FitsSlotMagicalArmShield(Ov002Effect *effect, int player, int slot) {
    int row;
    int offset;

    if (slot >= MONSTER_SLOTS)
        return 0;
    if (player == effect->player)
        return 0;

    row = PLAYER_OFFSET(player);
    offset = SLOT_OFFSET(slot);

    if (*(u16 *)(gOv002_Duel_SlotActive + row + offset) == 0)
        return 0;

    {
        char *base = (char *)&DUEL + row;
        char *cards = base + 0x30;
        Ov002CardWord *card = (Ov002CardWord *)(cards + offset);
        if (card->id == 0)
            return 0;
    }

    if (Ov002_CanTargetSlot(effect, player, slot) == 0)
        return 0;
    if (BATTLE.player == player && BATTLE.slot == slot)
        return 0;

    if (Ov002_CanChangeControl(player, slot, effect->id) == 0)
        return 0;
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0)
        return 1;
    return 0;
}
