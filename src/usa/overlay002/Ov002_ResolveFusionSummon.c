#include "../game/ov002_fusion_effect.h"
#include "game/ov002_screen.h"

extern int Card_GetAttack(int id);
extern int Card_AllowsFusionSubstitute(int x);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_FindSlotByCopy(int copy);
extern int Ov002_FindInExtraDeck(int side, int id);
extern int Ov002_FindInHand(int player, u32 copy);
extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flags);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(int player, void *card, int flags);
extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);
extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);
extern int Ov002_GetOwnFusionMaterialAction(int player, int area, int index);
extern void *Ov002_FindHandOrFieldFusionMaterial(int a);
extern int Ov002_CanFuseFromHandOrField(int player, int fusionId);
/* The test ignores the previous link. Passing it keeps the original call sequence. */
extern int Ov002_CanActivateFusionFromList(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_PayChainEnergyCost(int player);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern int Ov002_StartScreenCommand(int command, int args, int, int);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

static inline int pack(u16 index, u16 copy) {
    return copy | (index << 16);
}

/* Copies assigned to monster slots are handled by the field mask. */
static inline u32 locate(int copy) {
    int slot;
    u32 location = Ov002_FindCard(copy);

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        location = FUSION.index == FUSION.materialBySlot[slot] ? 0 : location;
    }
    return location;
}

/* Record the choices first, then move field materials together and other copies one at a time. */
int Ov002_ResolveFusionSummon(Ov002Effect *effect, Ov002Effect *previous) {
    char prompt[256];
    int player = effect->player ^ effect->swapPlayer;
    int i, index, flags;
    u32 location, copy;
    unsigned char area;
    Ov002CardWord *cardWord;

    switch (FUSION.step) {
    case RESOLVE_BEGIN:
        if (!Ov002_CanActivateFusionFromList(effect, previous)) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_FUSION);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e: {
        Ov002CardWord *cardWord;
        FUSION.fusionId = Ov002_GetChosenListCard()->id;
        cardWord = Ov002_GetChosenListCard();
        FUSION.fusionCopy = Ov002_GetChosenListCard()->index * 2 + cardWord->player;
        if (!Ov002_CanFuseFromHandOrField(player, FUSION.fusionId)) {
            return 0;
        }
        FUSION.required = Ov002_GetFusionMaterialCount(FUSION.fusionId);
        FUSION.unk6b0 = Card_AllowsFusionSubstitute(FUSION.fusionId) == 0;
        FUSION.index = 0;
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            return 0x64;
        }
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
        Ov002_StartKind7LocalSelection(Ov002_GetOwnFusionMaterialAction);
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked()) {
            int cardId;
            int copy;
            Ov002CardWord *cardWord;
            u32 n;
            if (DUEL.selectedArea <= LAST_MONSTER_SLOT) {
                cardId = Ov002_GetSlotCardId(DUEL.selectedPlayer, DUEL.selectedArea +
                        DUEL.selectedIndex);
            } else {
                cardId = Ov002_GetRawCardIdAt(DUEL.selectedPlayer, DUEL.selectedArea,
                        DUEL.selectedIndex);
            }
            cardWord = Ov002_GetCardWord(DUEL.selectedPlayer, DUEL.selectedArea,
                    DUEL.selectedIndex);
            copy = ((Ov002CardWord *)Ov002_GetCardWord(DUEL.selectedPlayer, DUEL.selectedArea,
                    DUEL.selectedIndex))->index * 2 + cardWord->player;
            if (Ov002_FindInHand(player, copy) >= 0) {
                Ov002_MatchFusionMaterialCard(cardId, 1);
            } else {
                Ov002_MatchFusionMaterialSlot(player, DUEL.selectedArea + DUEL.selectedIndex, 1);
            }
            FUSION.copies[(FUSION.start + FUSION.index) & 127] = copy;
            n = FUSION.index;
            LIST_CARDS[n] = *(Ov002CardWord *)Ov002_GetCardWordByCopy(copy);
            Ov002_StartScreenCommand(SCREEN_MARK_MATERIAL, DUEL.selectedPlayer, DUEL.selectedArea,
                    pack(n, copy));
            FUSION.index++;
            if (FUSION.index < FUSION.required) {
                return 0x7d;
            }
            if (FUSION.fusionId == CHIMERATECH_OVERDRAGON) {
                FUSION.materialCodes[1] = 7;
                if (Ov002_FindHandOrFieldFusionMaterial(player)) {
                    return 0x7d;
                }
                FUSION.required = FUSION.index;
            }
            FUSION.index = 0;
            return 0x64;
        }
        if (FUSION.fusionId == CHIMERATECH_OVERDRAGON && FUSION.index >= 2) {
            FUSION.required = FUSION.index;
            FUSION.index = 0;
            return 0x64;
        }
        Ov002_StartScreenCommand(SCREEN_CLEAR_MATERIALS, 0, 0, 0);
        return RESOLVE_BEGIN;
    case 0x64:
        if (FUSION.index == 0) {
            u32 mask = 0;
            for (i = 0; i < (int)FUSION.required; i++) {
                int location = Ov002_FindCard(FUSION.copies[(FUSION.start + i) & 127]);
                Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_SHOW_FUSION_MATERIAL, (unsigned char)((u16)location >> 8), i,
                        FUSION.copies[(FUSION.start + i) & 127]);
            }
            FUSION.totalAttack = 0;
            for (i = 0; i < MONSTER_SLOTS; i++) {
                FUSION.materialBySlot[i] = 0xffff;      /* no material here */
            }
            for (i = 0; i < (int)FUSION.required; i++) {
                int location = Ov002_FindSlotByCopy(FUSION.copies[(FUSION.start + i) & 127]);
                if (location >= 0) {
                    int slot = (unsigned char)((u16)location >> 8);
                    FUSION.materialBySlot[slot] = i;
                    mask |= 1 << (slot + player * 16);
                    if (FUSION.fusionId == UFOROID_FIGHTER) {
                        FUSION.totalAttack += Ov002_GetSlotBaseAttack(player, slot);
                    }
                }
            }
            switch (effect->id) {
            case FUSION_GATE:
            case MIRACLE_FUSION:
            case DRAGONS_MIRROR:
            case OVERLOAD_FUSION:
                Ov002_RemoveSlotsFromPlay(effect, mask, 0x20);
                break;
            default:
                Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0x20);
                break;
            }
        }
        while (FUSION.index < FUSION.required) {
            copy = FUSION.copies[(FUSION.start + FUSION.index) & 127];
            location = locate(copy);
            area = (u16)location >> 8;
            if (area == HAND) {
                index = (u16)(location >> 16);
                flags = Ov002_GoesToGrave(copy) ? 0x20 : 0x10;
                Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_RECORD_FUSION_MATERIAL, HAND, FUSION.index, copy);
                Ov002_PayChainEnergyCost(player);
                if (effect->id == FUSION_GATE) {
                    cardWord = &DUEL.players[player & 1].hand[index];
                    Ov002_QueueRemoveFromPlayByHandCopy(player, cardWord, flags);
                } else {
                    cardWord = &DUEL.players[player & 1].hand[index];
                    Ov002_SendHandCardToGrave(player, cardWord, flags);
                }
                if (FUSION.fusionId == UFOROID_FIGHTER) {
                    FUSION.totalAttack += Card_GetAttack(cardWord->id);
                }
                FUSION.index++;
                return 0x64;
            } else if (area == GRAVE) {
                index = (u16)(location >> 16);
                Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_RECORD_FUSION_MATERIAL, GRAVE, FUSION.index, copy);
                cardWord = &DUEL.players[player & 1].grave[index];
                Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(player, cardWord, 0x10);
                if (FUSION.fusionId == UFOROID_FIGHTER) {
                    FUSION.totalAttack += Card_GetAttack(cardWord->id);
                }
                FUSION.index++;
                return 0x64;
            } else {
                FUSION.index++;
            }
        }
        return 0x63;
    case 0x63:
        Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_FUSION,
                FUSION.fusionId, FUSION.fusionCopy, FUSION.required);
        index = Ov002_FindInExtraDeck(player, FUSION.fusionCopy);
        Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[player & 1].extra[index], 1, (effect->id << 16) |
                1);
        return 0;
    }
    return 0;
}
