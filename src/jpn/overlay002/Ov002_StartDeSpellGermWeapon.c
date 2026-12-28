#include "../game/ov002_chain.h"
#include "game/ov002_screen.h"

extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_StartScreenCommand(int command, int args, int c, int d);
extern int Ov002_TributeOwnSlots(int player, int mask);

/* The player picks monsters to Tribute, at most as many as the opponent has deck cards.
 * Ov002_CanTribute can also allow monsters of the opponent. targets[0] and targets[1] are
 * the slot masks, targets[2] the number picked. */
int Ov002_StartDeSpellGermWeapon(Ov002Effect *effect) {
    int side;
    int slot;
    int count;
    u32 deckCount;
    Ov002Slot *slots;

    count = Ov002_CountFittingSlots(effect);
    deckCount = DUEL.players[(1 - effect->player) & 1].deckCount;
    if ((u32)count >= deckCount) {
        count = deckCount;
    }
    switch (EFFECTS.startState) {
    case 0:
        effect->targets[1] = 0;
        effect->targets[0] = 0;
        effect->targets[2] = 0;
        if (count == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, 0x74);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsUnmarkedSlot);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            side = DUEL.selectedPlayer;
            slot = DUEL.selectedArea;
            slot += DUEL.selectedIndex;
            slots = DUEL.players[side & 1].slots;
            Ov002_StartScreenCommand(SCREEN_MARK_TRIBUTE, side, slot,
                    slots[slot].card.index * 2 + slots[slot].card.player);
            effect->targets[side] |= 1 << slot;
            effect->targets[2]++;
            if (effect->targets[2] >= count) {
                EFFECTS.startState++;
            } else {
                EFFECTS.startState--;
            }
            return 0;
        }
        if (effect->targets[2] == 0) {
            Ov002_StartScreenCommand(SCREEN_CLEAR_TRIBUTES, 0, 0, 0);
            EFFECTS.startState = 0;
            return 0;
        }
        EFFECTS.startState++;
        return 0;
    case 3:
        Ov002_TributeOwnSlots(effect->player, effect->targets[0] | (effect->targets[1] << 16));
        return 1;
    }
    return 0;
}
