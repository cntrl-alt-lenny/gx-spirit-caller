#include "../game/ov002_effect_steps.h"

extern int func_0202f418(int card);
extern int Ov002_SlotMatchesCardId(int, int, int);
extern int func_ov002_021c22cc(int player, int index);

int Ov002_FitsSlotSendSpecifiedOwnMonster(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (func_ov002_021c22cc(player, slot) == 0) {
        return 0;
    }
    switch (effect->id) {
    case CATHEDRAL_OF_NOBLES:
        return Ov002_SlotMatchesCardId(player, slot, MYSTICAL_BEAST_SERKET);
    case 0x18a3:
        switch (effect->unk7) {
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
        return func_0202f418(Ov002_GetSlotCardId(player, slot));
    }
    return 0;
}
