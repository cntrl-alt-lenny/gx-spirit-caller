#include "../game/ov002_fusion_effect.h"
#include "../game/ov002_effect.h"

#define SUMMON_SLOT (*(int *)FUSION.pad5ac)     /* the same word as EFFECTS.targetIndex */
#define NEXT_COPY ((FUSION.start + FUSION.index) & 127)

/* Kinds of the card's slot entries. MATERIAL_ENTRY and FUSION_ENTRY go on its own slot;
 * SUMMONED_LINK goes on the summoned monster and points back to the card. */
enum { MATERIAL_ENTRY = 3, FUSION_ENTRY = 0x41, SUMMONED_LINK = 7 };

extern u16 gOv002_ExtraTargets[];               /* the same bytes as FUSION.copies */
extern int Card_GetAttack(int id);
extern void Ov002_SelectListCardByOrder(int order);
extern int Ov002_GetCurrentTurnEffectValue(int player, int slot, int effectId);
extern int Ov002_FindInExtraDeckById(int player, int cardId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effect, int kind, u16 value);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int player, int id, int all, int flag);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int arg2);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

/* Category 0 sends the materials from the Deck and notes them and the Fusion Monster in the card's
 * slot. The later call summons the monster from those notes. */
int Ov002_ResolveDelayedFusionFromDeck(Ov002Effect *effect, Ov002Effect *previous) {
    char text[256];
    int player = effect->player ^ effect->swapPlayer;

    if (effect->category == 0) {
        switch (FUSION.step) {
        case RESOLVE_BEGIN:
            if (!DUEL.players[effect->player & 1].extraCount) {
                return 0;
            }
            if (!DUEL.players[effect->player & 1].deckCount) {
                return 0;
            }
            if (Ov002_CountListableCards(player, effect->id, 0) == 0) {
                Ov002_ShowPrompt(player, MSG_NO_SUMMON);
                return 0x6e;
            }
            Ov002_ShowPrompt(effect->player, MSG_CHOOSE_FUSION);
            return 0x7f;
        case 0x7f:
            Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, 0);
            return 0x7e;
        case 0x7e: {
            Ov002CardWord *card;
            FUSION.fusionId = Ov002_GetChosenListCard()->id;
            card = Ov002_GetChosenListCard();
            FUSION.fusionCopy = Ov002_GetChosenListCard()->index * 2 + card->player;
            FUSION.required = Ov002_GetFusionMaterialCount(FUSION.fusionId);
            FUSION.unk6b0 = 1;                  /* 1 rules out substitutes */
            FUSION.index = 0;
            Ov002_LoadFusionRequirements();
            Ov002_RequestShowSelection(1 - player, effect->id, FUSION.fusionId);
            return 0x7d;
        }
        case 0x7d:
            if (FUSION.fusionId == CHIMERATECH_OVERDRAGON) {
                Ov002_ShowPrompt(player, MSG_CHOOSE_MATERIALS);
            } else {
                Ov002_FormatDialogNumber(text, (const char *)MSG_CHOOSE_MATERIAL_COUNT,
                        FUSION.required);
                Ov002_ShowPrompt(player, (int)text);
            }
            return 0x7c;
        case 0x7c: {
            u32 left;
            int fusionId = FUSION.fusionId;
            if (fusionId == CHIMERATECH_OVERDRAGON && FUSION.index >= 2) {
                Ov002_OpenCardList(player, 0x48, effect->id, fusionId);
                return 0x7b;
            }
            if (fusionId == 0x157e) {
                Ov002_OpenCardList(player, 0xb, effect->id, fusionId);
                return 0x7b;
            }
            left = FUSION.required - FUSION.index;
            if (left == Ov002_CountListableCards(player, effect->id, fusionId)) {
                if (left >= 32) {
                    left = 32;
                }
                Ov002_OpenCardList(player, left + 6, effect->id, FUSION.fusionId);
                return 0x7b;
            } else {
                Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, FUSION.fusionId);
            }
            return 0x7b;
        }
        case 0x7b: {
            u32 i = 0, chosenCount = DUEL.dialogResult;
            for (; i < chosenCount; i++) {
                Ov002CardWord *card;
                Ov002_SelectListCardByOrder(i + 1);
                Ov002_MatchFusionMaterialCard(Ov002_GetChosenListCard()->id, 1);
                card = Ov002_GetChosenListCard();
                FUSION.copies[NEXT_COPY] = Ov002_GetChosenListCard()->index * 2 + card->player;
                FUSION.index++;
                chosenCount = DUEL.dialogResult;
            }
            if (FUSION.index < FUSION.required) {
                return 0x7c;
            }
            if (FUSION.fusionId == CHIMERATECH_OVERDRAGON) {
                if (FUSION.index == 2 && FUSION.index - chosenCount < 2) {
                    FUSION.materialCodes[1] = 7;
                    if (Ov002_CountListableCards(player, effect->id, FUSION.fusionId)) {
                        return 0x7c;
                    }
                }
                FUSION.required = FUSION.index;
            }
            return 0x7a;
        }
        case 0x7a:
            FUSION.required = FUSION.index;
            FUSION.index = 0;
            Ov002_BeginEventGroup();
        case 0x79:
            if (FUSION.index < FUSION.required) {
                int materialCopy = gOv002_ExtraTargets[NEXT_COPY];
                Ov002_QueueRemoveFromPlayOrSendToGrave(player, materialCopy, 0);
                Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, MATERIAL_ENTRY,
                        materialCopy);
                FUSION.index++;
                return 0x79;
            }
            Ov002_EndEventGroup();
            Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, FUSION_ENTRY,
                    (u16)FUSION.fusionId);
            return 0x6d;
        case 0x6e:
            Ov002_RequestShowOtherDeck(1 - player);
            return 0x6d;
        case 0x6d:
            Ov002_QueueDeckShuffle(player);
            return 0;
        }
    } else {
        switch (FUSION.step) {
        case RESOLVE_BEGIN: {
            int extraIndex;
            Ov002CardWord *card;
            u32 next;
            FUSION.fusionId = Ov002_GetCurrentTurnEffectValue(effect->player, effect->slot,
                    effect->id);
            extraIndex = Ov002_FindInExtraDeckById(player, FUSION.fusionId);
            if (extraIndex < 0) {
                return 0;
            }
            card = &DUEL.players[player & 1].extra[extraIndex];
            FUSION.fusionCopy = COPY_AT(card);
            FUSION.required = 0;
            FUSION.totalAttack = 0;
            if (!Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) ||
                    Ov002_CountActiveCards(NON_FUSION_AREA)) {
                Ov002_SendDeckCardsToGraveOrRemoveById(effect->player, FUSION.fusionId, 0, 0);
                return 0;
            }
            next = DUEL.players[effect->player & 1].slots[effect->slot].chain;
            while (next) {
                Ov002Node *node = &DUEL.nodes[next];
                int materialCopy;
                next = node->next;
                if (node->kind == MATERIAL_ENTRY && node->effectId == effect->id) {
                    materialCopy = node->value;
                    if (FUSION.fusionId == UFOROID_FIGHTER) {
                        FUSION.totalAttack += Card_GetAttack(DUEL.records[materialCopy].id);
                    }
                    FUSION.copies[(FUSION.start + FUSION.required) & 127] = materialCopy;
                    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) |
                                    DUEL_CMD_RECORD_FUSION_MATERIAL),
                            0x10, (u16)FUSION.required, (u16)materialCopy);
                    FUSION.required++;
                }
            }
            Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_FUSION),
                    (u16)FUSION.fusionId, (u16)FUSION.fusionCopy, (u16)FUSION.required);
            SUMMON_SLOT = Ov002_FindFreeMonsterZone(player);
            func_ov002_0227acc8(player, card, 1, (effect->id << 16) | 1);
            return 0x7f;
        }
        case 0x7f:
            Ov002_QueueAddSlotEffect(player, SUMMON_SLOT,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), SUMMONED_LINK, 0);
            return 0;
        }
    }
    return 0;
}
