#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSlotGoToGrave(int player, int index);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);

/* Unless the End Phase event started it, request that the player's face-up Sarcophagus cards go to
 * the grave. A rule can remove them from play instead. targets[2] tells Resolve whether every one
 * of them passed Ov002_CanSlotGoToGrave. */
int Ov002_StartSendSarcophagusSet(Ov002Effect *effect) {
    int slot, allPassed, slotMask;

    if (effect->event != EVENT_END_PHASE) {
        allPassed = 1;
        slotMask = 0;
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            int player = effect->player;

            if (SLOT(player, slot).faceUp != 0) {
                switch (SLOT(player, slot).card.id) {
                case 0x17ad:
                case 0x17ae:
                case THE_FIRST_SARCOPHAGUS:
                    slotMask |= 1 << (slot + (player << 4));
                    allPassed &= Ov002_CanSlotGoToGrave(player, slot);
                    break;
                }
            }
        }
        Ov002_SendSlotsWithoutSourceId((u16 *)effect, slotMask);
        effect->targets[2] = allPassed;
    }
    return 1;
}
