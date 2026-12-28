#include "../game/ov002_effect_choices.h"
#include "../game/ov002_chain.h"

/* Here targets 1 to 3 of the effect hold a card id, a copy and a number of materials. */

extern Ov002CardWord gOv002_CardListCards[];
extern int gOv002_PlayerTypes[];
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *card);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_CheckFusionMaterialArray(int fusionId, int materialCount, Ov002CardWord *cards);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_AskYesNo(int text);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveDeFusion(Ov002Effect *effect) {
    int player, slot;
    int location = Ov002_GetTargetSlot(effect, 0);
    player = (u8)location;
    slot = (u8)((u16)location >> 8);
    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        Ov002Slot *row;
        int required;
        if (!Ov002_IsTargetStillThere(effect, 0, 0)) {
            return 0;
        }
        if (!Ov002_EffectStillFitsSlot(effect, player, slot)) {
            return 0;
        }
        row = gOv002_Duel.players[player & 1].slots;
        effect->targets[1] = row[slot].card.id;
        effect->targets[2] = COPY(row[slot].card);
        Ov002_ReturnSlotToDeck(effect, player, slot);
        if (!Ov002_PassesRevivalMarkCheck(&row[slot].card)) {
            return 0;
        }
        required = Ov002_GetFusionMaterialCount(effect->targets[1]);
        effect->targets[3] = Ov002_ListCards(effect->player, effect->id, effect->targets[2]);
        if (effect->targets[3] < required) {
            return 0;
        }
        if (!Ov002_CheckFusionMaterialArray(effect->targets[1], effect->targets[3],
                gOv002_CardListCards)) {
            return 0;
        }
        if (Ov002_CountActiveCards(NECROVALLEY)) {
            if (!Ov002_CountActiveCardsOf(effect->player, 0x158b, -1)) {
                return 0;
            }
        }
        return 0x7f;
    }
    case 0x7f: {
        int i;
        int count = effect->targets[3];
        Ov002CardWord *material;
        i = 0;
        if (count > 0) {
            material = gOv002_CardListCards;
            do {
                int graveIndex = Ov002_FindInGrave(effect->player, COPY_AT(material));
                if (!Ov002_CanSpecialSummonFromGrave(effect->player, effect->player, graveIndex)) {
                    return 0;
                }
                i++;
                material++;
            } while (i < count);
        }
        if (!Ov002_CanSpecialSummon(effect->player)) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) < count) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            gOv002_Duel.dialogResult = 1;
        } else {
            Ov002_AskYesNo(0x59);
        }
        return 0x7d;
    }
    case 0x7d:
        if (!gOv002_Duel.dialogResult) {
            return 0;
        }
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x7c;
    case 0x7c: {
        int count = effect->targets[3];
        Ov002_StartSpecialSummonAskPosition(effect->player,
                &gOv002_CardListCards[EFFECTS.targetIndex], 1, 0);
        EFFECTS.targetIndex++;
        return EFFECTS.targetIndex < count ? 0x7c : 0x7b;
    }
    case 0x7b:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
