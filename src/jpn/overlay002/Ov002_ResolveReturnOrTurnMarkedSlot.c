#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon.h"

extern char gOv002_Duel_BattlePosition[];

int Ov002_ResolveReturnOrTurnMarkedSlot(Ov002Effect *effect) {
    int location = (int)effect->value;
    int player = (unsigned char)location;
    int slot = (unsigned char)(((int)(unsigned short)location) >> 8);
    int effectId = effect->id;

    if (Ov002_SlotHasEffect(player, slot, effectId) != 0) {
        switch (effect->id) {
        case 0x1700:
            Ov002_ReturnSlotToHand(effect, player, slot);
            break;
        case 0x1749:
            Ov002_ReturnSlotToDeck(effect, player, slot);
            break;
        case 0x1703:
            if (gOv002_Duel.players[player & 1].slots[slot].battlePosition == 0) {
                Ov002_TryChangePosition(effect, player, slot, 0, 1);
            }
            break;
        }
    }
    return 0;
}
