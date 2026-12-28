#include "../game/ov002_effect_steps.h"

extern int Card_IsElementalHero(int id);
extern int Card_IsElementalOrDestinyHero(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Ov002_GetCopyEffectValue(int copy, int effectId);
extern int Ov002_CountFaceUpSlotMatches(int player, int cardId);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetSlot(int player, int area);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

int Ov002_ResolveDestroyCountedTargets(Ov002Effect *effect) {
    char buffer[256];
    int count, mode, id;

    id = effect->id;
    count = 0;
    mode = 1;
    int n;

    switch (id) {
    case 0x18e0:
        count = effect->removal.removedCount;
        break;
    case R_RIGHTEOUS_JUSTICE:
        count = Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsElementalHero);
        break;
    case 0x1a28:
        count = Ov002_GetCopyEffectValue(effect->copy, id);
        mode = 0;
        break;
    case 0x1a9f:
        count = Ov002_CountFaceUpSlotMatches(0, id);
        count += Ov002_CountFaceUpSlotMatches(1, id);
        break;
    case ELEMENTAL_HERO_AIRMAN: {
        int index, offset;
        int side;
        n = Ov002_CountFaceUpMonstersWhere(effect->player,
                Card_IsElementalOrDestinyHero);
        side = effect->player;
        offset = 0x868 * (side & 1);
        index = effect->slot * (int)sizeof(Ov002Slot);
        count = n;
        if (SLOT(effect->player, effect->slot).card.index * 2 + SLOT(effect->player,
                effect->slot).card.player == effect->copy) {
            if (SLOT(effect->player, effect->slot).faceUp) {
                count--;
            }
        }
        mode = 0;
        break;
    }
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        effect->targets[1] = 0;
        effect->targets[0] = 0;
        if (count <= 0) {
            return 0;
        }
        EFFECTS.targetIndex = count;
        n = Ov002_CountFittingSlots(effect);
        if (n == 0) {
            return 0;
        }
        if (mode && n < EFFECTS.targetIndex) {
            return 0;
        }
        if (mode) {
            Ov002_FormatDialogNumber(buffer, (const char *)0x71, EFFECTS.targetIndex);
            Ov002_ShowPrompt(effect->player, (int)buffer);
        } else {
            Ov002_ShowPrompt(effect->player, MSG_DESTROY_CARD);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_CountSlotsWhere(effect, Ov002_EffectFitsUnmarkedSlot) == 0) {
            return 0x7c;
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked()) {
            int side = DUEL.selectedPlayer;
            int bit = DUEL.selectedArea + DUEL.selectedIndex;
            effect->targets[side] |= 1 << bit;
            Ov002_QueueShowTargetSlot(side, bit);
            if (--EFFECTS.targetIndex) {
                return 0x7f;
            }
            return 0x7c;
        }
        if (!mode && count != EFFECTS.targetIndex) {
            return 0x7c;
        }
        return 0x7f;
    case 0x7c:
        Ov002_DestroySlots(effect, effect->targets[0] | effect->targets[1] << 16);
        return 0;
    }
    return 0;
}
