#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "game/ov002_screen.h"

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern unsigned int Ov002_GetSlotAttributeMask(unsigned int player, unsigned int slot);
extern unsigned int Ov002_CountSetBits(unsigned int bits);
extern int Ov002_TributeOwnSlots(int player, int mask);
extern int Ov002_IsUnselectedStatTribute(void *a, int b, int c);
extern int Ov002_StartScreenCommand(int command, int args, int c, int d);

/* The player picks Tributes until four attributes are covered. targets[0] has the attributes of
 * the monsters with one, targets[1] counts those with several, targets[2] and targets[3] are
 * the slot masks. */
int Ov002_StartElementalBurst(Ov002Effect *effect) {
    int side, slot;
    u32 attributes;
    Ov002Slot *slots;

    switch (EFFECTS.startState) {
    case 0:
        effect->targets[0] = 0;
        effect->targets[1] = 0;
        effect->targets[3] = 0;
        effect->targets[2] = 0;
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_TRIBUTE);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_StartSlotSelection(
                effect->player, effect->id, (int)Ov002_IsUnselectedStatTribute);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            side = DUEL.selectedPlayer;
            slot = DUEL.selectedArea + DUEL.selectedIndex;
            attributes = Ov002_GetSlotAttributeMask(side, slot);
            (&effect->targets[0])[side + 2] |= 1 << slot;
            slots = DUEL.players[side & 1].slots;
            Ov002_StartScreenCommand(SCREEN_MARK_TRIBUTE, side, slot,
                    slots[slot].card.index * 2 + slots[slot].card.player);
            if ((int)Ov002_CountSetBits(attributes) > 1) {
                effect->targets[1]++;
            } else {
                effect->targets[0] |= attributes;
            }
            if ((int)(effect->targets[1] + Ov002_CountSetBits(effect->targets[0])) >= 4) {
                Ov002_TributeOwnSlots(
                        effect->player, effect->targets[2] | (effect->targets[3] << 16));
                return 1;
            }
            EFFECTS.startState--;
            return 0;
        }
        Ov002_StartScreenCommand(SCREEN_CLEAR_TRIBUTES, 0, 0, 0);
        EFFECTS.startState = 0;
        return 0;
    default:
        return 0;
    }
}
