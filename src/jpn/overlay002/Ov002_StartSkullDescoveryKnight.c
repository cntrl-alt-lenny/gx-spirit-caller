#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_QueueTributeCardInBattleBuffer(int combatant);
extern void Ov002_TributeOwnSlot(int player, int slot);

/* The cost: tributes this card. A location from Ov002_FindCard that names a monster slot has an
 * index only if the card was found in the saved slots of the battle. */
int Ov002_StartSkullDescoveryKnight(Ov002Effect *effect) {
    u32 location = Ov002_FindCard(effect->copy);
    int slot = (u8)((u16)location >> 8);

    if ((u32)slot <= LAST_MONSTER_SLOT) {
        u16 index = (u16)(location >> 16);

        if (index != 0) {
            int isTarget = 0;

            if (effect->player == BATTLE.other && effect->slot == BATTLE.otherSlot) {
                isTarget = 1;
            }
            Ov002_QueueTributeCardInBattleBuffer(isTarget);
        } else {
            Ov002_TributeOwnSlot(effect->player, effect->slot);
        }
    }
    return 1;
}
