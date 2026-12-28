#include "../game/ov002_chain.h"

extern int gOv002_PlayerTypes[];
extern int Ov002_ResolveNegateAndDestroyEffect(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_FitsSlotOpposingFaceUpGroupEffect(Ov002Effect *effect, int player, int slot);
extern int Ov002_AskYesNo(int text);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_BeginEventGroup(void);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveJudgmentOfAnubis(Ov002Effect *effect, Ov002Effect *previous, int unused, int d) {
    int index, area, player;

    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_ResolveNegateAndDestroyEffect(effect, previous);
        return 0x7f;
    case 0x7f:
        if (Ov002_CountSlotsWhere(effect, Ov002_FitsSlotOpposingFaceUpGroupEffect) == 0) return 0;
        if (gOv002_PlayerTypes[effect->player] == 1) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNo(0x68);
        }
        return 0x7e;
    case 0x7e:
        if (DUEL.dialogResult == 0) return 0;
        Ov002_StartKind10SlotSelection(effect->player, effect->id,
                Ov002_FitsSlotOpposingFaceUpGroupEffect);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) return 0x7f;
        player = DUEL.selectedPlayer;
        area = DUEL.selectedArea;
        index = DUEL.selectedIndex;
        Ov002_BeginEventGroup();
        Ov002_DestroySlot(effect, player, area + index);
        Ov002_DealEffectDamage(effect,1 - effect->player,
                Ov002_GetSlotAttack(player, area + index));
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
