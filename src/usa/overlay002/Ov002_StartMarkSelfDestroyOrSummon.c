#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon_rules.h"
#include "../game/ov002_target_slot.h"

int Ov002_StartMarkSelfDestroyOrSummon(Ov002Effect *self, Ov002Effect *previous) {
    int flags;
    int first, second, third;
    Ov002Player *table;
    switch (EFFECTS.startState) {
    case 0:
        flags = 0;
        table = &gOv002_Duel.players[self->player & 1];
        if (COPY(table->slots[self->slot].card) == self->copy) {
            flags |= 1;
        }
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOtherFaceUpSpellTrap)) {
            flags |= 2;
        }
        table = &gOv002_Duel.players[self->player & 1];
        if (COPY(table->slots[self->slot].card) == self->copy &&
                Ov002_CanActivateSpecialSummonWithFreeZone(self, previous)) {
            if (Ov002_IsSummonTypeAndAttributeAllowed(self->player, 0x19ed)) {
                flags |= 4;
            }
        }
        if (gOv002_PlayerTypes[self->player] == 1) {
            if (flags & 4) {
                gOv002_Duel.dialogResult = 2;
            } else if (flags & 2) {
                gOv002_Duel.dialogResult = 1;
            } else {
                gOv002_Duel.dialogResult = 0;
            }
        } else {
            first = Ov002_GetEffectOptionMessage(self->id, 0);
            second = Ov002_GetEffectOptionMessage(self->id, 1);
            third = Ov002_GetEffectOptionMessage(self->id, 2);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, first, second, third, 0, flags);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        self->targets[2] = gOv002_Duel.dialogResult + 1;
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        EFFECTS.startState++;
        return 0;
    case 2:
        return 1;
    }
    return 0;
}
