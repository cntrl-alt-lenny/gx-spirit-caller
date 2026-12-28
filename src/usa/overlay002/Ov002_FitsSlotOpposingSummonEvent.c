#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

int Ov002_FitsSlotOpposingSummonEvent(Ov002Effect *effect, int player, int slot) {
    unsigned int i;

    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (effect->id == BOTTOMLESS_TRAP_HOLE) {
        if (Ov002_GetSlotAttack(player, slot) < 1500) {
            return 0;
        }
    }
    if (effect->targets[0] == 0) {
        int count = EFFECTS.eventCount;
        for (i = 0; i < count; i++) {
            unsigned int type = EFFECTS.events[i];
            switch (type) {
            case 6:
            case 7:
            case 8:
                Ov002AiEventDetail *item = &gOv002_Chain_EventDetails[i];
                if (player == item->player && slot == item->slot) {
                    return effect->player != (item->bit16 ^ item->player);
                }
            }
        }
    } else {
        return Ov002_SlotHasEffectValue(player, slot, EFFECT_KEY_SUMMON_TARGET, effect->copy);
    }
    return 0;
}
