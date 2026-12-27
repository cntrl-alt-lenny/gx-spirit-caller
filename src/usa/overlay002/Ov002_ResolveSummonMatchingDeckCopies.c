#include "../game/ov002_effect_steps.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MIN2(a, b) ((a) > (b) ? (b) : (a))

extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveSummonMatchingDeckCopies(Ov002Effect *effect, int previous) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
            int targetPlayer, targetSlot;
            int card;
            int count;
            int packed = Ov002_GetTargetSlot(effect, 0);
            targetPlayer = (u8)packed;
            targetSlot = (u8)((u16)packed >> 8);
            if (Ov002_EffectStillFitsSlot((int)effect, targetPlayer, targetSlot) != 0) {
                card = Ov002_GetSlotCardId(targetPlayer, targetSlot);
                EFFECTS.targetIndex = card;
                if (Card_IsToken(card) != 0) {
                    return 0;
                }
                if (Card_IsMonster(card) == 0) {
                    return 0;
                }
                effect->targets[1] = Ov002_ListCards(effect->player, effect->id, card);
                count = effect->targets[1];
                if (count == 0) {
                    Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
                    return 0x6e;
                }
                if (count >= Ov002_CountFreeMonsterZones(effect->player)) {
                    count = Ov002_CountFreeMonsterZones(effect->player);
                }
                effect->targets[1] = count;
                Ov002_ShowPrompt(effect->player, MSG_SUMMON_MONSTERS);
                return 0x7e;
            }
        }
        return 0;
    case 0x7e:
        switch (effect->id) {
        case MACHINE_DUPLICATION:
            Ov002_OpenCardList(effect->player, MIN(MIN2(effect->targets[1], 2),
                    32) + LIST_ADJUSTED_BASE,
                    effect->id, EFFECTS.targetIndex);
            break;
        case THE_LEAGUE_OF_UNIFORM_NOMENCLATURE:
            Ov002_OpenCardList(effect->player, MIN(effect->targets[1], 32) + 6, effect->id,
                    EFFECTS.targetIndex);
            break;
        }
        return 0x7d;
    case 0x7d: {
        int count;
        effect->targets[0] = 0;
        count = TURN.dialogResult;
        effect->targets[1] = count;
        func_ov002_021e2a4c();
        return 0x7c;
    }
    case 0x7c:
        if (effect->targets[0] < effect->targets[1]) {
            Ov002CardWord *entry = Ov002_GetListCardByOrder(effect->targets[0] + 1);
            func_ov002_0227acc8(effect->player, entry, 1, effect->id << 16);
            effect->targets[0]++;
            return 0x7c;
        }
        func_ov002_021e2b6c();
        return 0x64;
    case 0x6e:
        func_ov002_0226af64(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
