#include "../game/ov002_fusion_effect.h"

extern int Card_AllowsFusionSubstitute(int x);
extern void Ov002_SelectListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_ResolveFusionSummon(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

/* Choose materials from the list and hand off to the common Fusion resolver at step 0x64. */
int Ov002_ResolveFusionFromList(Ov002Effect *effect, Ov002Effect *previous) {
    char prompt[256];
    u32 player = effect->player ^ effect->swapPlayer;

    switch (FUSION.step) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateEffect(effect, previous) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(player, MSG_CHOOSE_FUSION);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e: {
        Ov002CardWord *cardWord;
        FUSION.fusionId = Ov002_GetChosenListCard()->id;
        cardWord = Ov002_GetChosenListCard();
        FUSION.fusionCopy = Ov002_GetChosenListCard()->index * 2 + cardWord->player;
        FUSION.required = Ov002_GetFusionMaterialCount(FUSION.fusionId);
        FUSION.unk6b0 = Card_AllowsFusionSubstitute(FUSION.fusionId) == 0; /* 1: no substitutes */
        FUSION.index = 0;
        Ov002_LoadFusionRequirements();
        if (FUSION.fusionId == CHIMERATECH_OVERDRAGON) {
            Ov002_ShowPrompt(player, MSG_CHOOSE_MATERIALS);
        } else {
            Ov002_FormatDialogNumber(prompt, (const char *)MSG_CHOOSE_MATERIAL_COUNT,
                    FUSION.required);
            Ov002_ShowPrompt(player, (int)prompt);
        }
        return 0x7d;
    }
    case 0x7d:
        if (FUSION.fusionId == CHIMERATECH_OVERDRAGON) {
            if (FUSION.index >= 2) {
                Ov002_OpenCardList(player, 0x48, effect->id, FUSION.fusionId);
                return 0x7c;
            }
        } else if (Ov002_CountFreeMonsterZones(player) != 0 || FUSION.index != 0) {
            if (FUSION.fusionId == 0x157e) {
                u32 n = 5 - FUSION.index;
                if (n >= 32) {
                    n = 32;
                }
                Ov002_OpenCardList(player, n + 6, effect->id, FUSION.fusionId);
                return 0x7c;
            } else {
                u32 n = FUSION.required - FUSION.index;
                if (n == Ov002_CountListableCards(player, effect->id, FUSION.fusionId)) {
                    if (n >= 32) {
                        n = 32;
                    }
                    Ov002_OpenCardList(player, n + 6, effect->id, FUSION.fusionId);
                    return 0x7c;
                }
            }
        }
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, FUSION.fusionId);
        return 0x7c;
    case 0x7c: {
        u32 i, chosenCount;
        Ov002CardWord *cardWord;
        u32 id;
        for (i = 0; i < (chosenCount = DUEL.dialogResult); i++) {
            Ov002_SelectListCardByOrder(i + 1);
            id = Ov002_GetChosenListCard()->id;
            if (Ov002_GetChosenListArea() == GRAVE) {
                Ov002_MatchFusionMaterialCard(id, 1);
            } else {
                Ov002_MatchFusionMaterialSlot(player, Ov002_GetChosenListArea(), 1);
            }
            cardWord = Ov002_GetChosenListCard();
            FUSION.copies[(FUSION.start + FUSION.index) & 127] = Ov002_GetChosenListCard()->index *
                    2 + cardWord->player;
            FUSION.index++;
        }
        if (FUSION.index < FUSION.required) {
            return 0x7d;
        }
        if (FUSION.fusionId == CHIMERATECH_OVERDRAGON) {
            if (FUSION.index == 2 && FUSION.index - chosenCount < 2) {
                FUSION.materialCodes[1] = 7;
                if (Ov002_CountListableCards(player, effect->id, FUSION.fusionId) != 0) {
                    return 0x7d;
                }
            }
            FUSION.required = FUSION.index;
        }
        FUSION.index = 0;
        return 0x64;
    }
    default:
        return Ov002_ResolveFusionSummon(effect, previous);
    }
}
