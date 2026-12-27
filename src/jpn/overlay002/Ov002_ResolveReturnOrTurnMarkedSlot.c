#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf0c2[];
extern int Ov002_ReturnSlotToHand(void *, int, int);
extern int Ov002_ReturnSlotToDeck(void *, int, int);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int, int);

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
            if (*(unsigned short *)(data_ov002_022cf0c2 + (player & 1) * (int)sizeof(Ov002Player) +
                    slot *
                    0x14) == 0) {
                Ov002_TryChangePosition(effect, player, slot, 0, 1);
            }
            break;
        }
    }
    return 0;
}
