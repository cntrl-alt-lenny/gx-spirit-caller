#include "../game/ov002_effect_steps.h"

extern int Card_IsInSet1A90(int card);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern int Ov002_CanSlotGoToGrave(int player, int index);

/* The player's own monster that this card asks for. 0x18a3 asks for three, one after another: choiceCount
 * counts them. */
int Ov002_FitsSlotSendSpecifiedOwnMonster(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
        return 0;
    }
    switch (effect->id) {
    case CATHEDRAL_OF_NOBLES:
        return Ov002_SlotMatchesCardId(player, slot, MYSTICAL_BEAST_SERKET);
    case 0x18a3:
        switch (effect->choiceCount) {
        case 0:
            return Ov002_SlotMatchesCardId(player, slot, 0x189e);
        case 1:
            return Ov002_SlotMatchesCardId(player, slot, 0x18a0);
        case 2:
            return Ov002_SlotMatchesCardId(player, slot, 0x189f);
        }
        break;
    case TRANSCENDENT_WINGS:
        return Ov002_SlotMatchesCardId(player, slot, WINGED_KURIBOH);
    case 0x1a9a:
        return Card_IsInSet1A90(Ov002_GetSlotCardId(player, slot));
    }
    return 0;
}
