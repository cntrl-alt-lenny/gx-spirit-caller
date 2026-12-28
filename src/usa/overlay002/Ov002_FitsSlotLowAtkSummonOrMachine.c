#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_FitsSlotLowAtkSummonOrMachine(Ov002Effect *effect, int player, int slot) {
    unsigned int i;

    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->id) {
    case CHAIN_DESTRUCTION:
        for (i = 0; i < EFFECTS.eventCount; i++) {
            int type = (unsigned char)EFFECTS.events[i];
            switch (type) {
            case 6:
            case 7:
            case 8:
                if (player == gOv002_Chain_EventDetails[i].player &&
                        slot == gOv002_Chain_EventDetails[i].slot) {
                    return Ov002_GetSlotAttack(player, slot) <= 2000;
                }
            }
        }
        break;
    case RARE_METALMORPH:
        return Ov002_GetSlotType(player, slot) == 7;
    }
    return 0;
}
