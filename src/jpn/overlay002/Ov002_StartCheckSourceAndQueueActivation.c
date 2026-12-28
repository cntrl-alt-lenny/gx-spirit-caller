#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern unsigned int Ov002_FindCard(unsigned int copy);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov002_StartCheckSourceAndQueueActivation(Ov002Effect *effect) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        unsigned int r = Ov002_FindCard(effect->copy);
        if ((u8)r == effect->player && (u8)((u16)r >> 8) == effect->slot) {
            if ((u16)(r >> 16) != 0xffff && *(u16 *)(gOv002_Duel_SlotActive + (effect->player & 1) *
                    0x868 + effect->slot * (int)sizeof(Ov002Slot)) != 0) {
                Ov002_QueueSetSlotFlag(effect->player, effect->slot, 5, 1);
                Ov002_QueueRemoveSlotEffect(effect->player, effect->slot, 0x1174, 1);
            }
            Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
            return 1;
        }
        if (effect->id == 0x1a90 && Ov002_CountFittingSlots(effect)) {
            Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
            return 1;
        }
        return -1;
    }
    Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
    return 1;
}
