#include "../game/ov002_effects.h"
#include "../game/ov002_turn.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CanActivateDefenceBattleEvent(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateEquipLinkOrDefenceBattle(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_STANDBY) {
        int location = Ov002_GetEquippedSlot(effect->player, effect->slot);
        u8 player = location;
        u8 slot = (u16)location >> 8;
        if (location != NO_LINK) {
            if (Ov002_GetSlotLinkKind(player, slot, effect->player, effect->slot) ==
                    FIRST_ATTACHMENT_KIND) {
                return 1;
            }
        }
        return 0;
    }
    return Ov002_CanActivateDefenceBattleEvent(effect, previous);
}
