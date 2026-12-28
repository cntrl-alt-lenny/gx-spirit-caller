#include "../game/ov002_effect.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_CanActivateDefenceBattleEvent(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateEquipLinkOrDefenceBattle(Ov002Effect *self, Ov002Effect *arg1) {
    if (self->event == 2) {
        int value = Ov002_GetEquippedSlot(self->player, self->slot);
        unsigned char lo = value;
        unsigned char hi = (unsigned short)value >> 8;
        if (value != 0xffff) {
            if (Ov002_GetSlotLinkKind(lo, hi, self->player, self->slot) == 10)
                return 1;
        }
        return 0;
    }
    return Ov002_CanActivateDefenceBattleEvent(self, arg1);
}
