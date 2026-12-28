#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotDefense(int player, int slot);

int Ov002_FitsSlotSummonTrapStatThreshold(Ov002Effect *effect, int player, int slot) {
    Ov002AiEventDetail *details = (Ov002AiEventDetail *)&effect->value;

    if (player == effect->player) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if ((unsigned short)(effect->event + 0xfffa) <= 1) {
        if (player != details->player) {
            return 0;
        }
        if (slot != details->slot) {
            return 0;
        }
        switch (effect->id) {
        case TRAP_HOLE:
            return Ov002_GetSlotAttack(player, slot) >= 1000;
        case HOUSE_OF_ADHESIVE_TAPE:
            return Ov002_GetSlotDefense(player, slot) <= 500;
        case EATGABOON:
            return Ov002_GetSlotAttack(player, slot) <= 500;
        }
    }
    return 0;
}
