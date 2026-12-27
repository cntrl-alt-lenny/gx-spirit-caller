#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

extern char data_ov002_022cf098[];

extern int Ov002_AiGetTargetMask(Ov002AiFilter filter);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern void Ov002_ClearSelectionAction(void);
extern int func_ov002_0227c588(int player, int priority, int id);
extern int Card_GetDeckLimit(int id);
extern int func_ov002_02281494(int id, int excludeConditional);
/* The unsigned division helper returns the remainder in the high word. */
extern unsigned long long _u32_div_f(u32, u32);
extern u32 Ov002_Random(u32 upperBound);
extern int Ov002_AiPickSlotByScore(int player, u32 mask, Ov002AiScore scoreSlot);
extern int Ov002_AiPickHandCardByScore(int player, Ov002AiFilter filter, Ov002AiScore score);
extern int Ov002_AiPickHandCardByStats(int player, Ov002AiFilter filter, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickRandomSlot(int player, u32 mask);
extern int func_ov002_0228ccb0(int player, u32 mask, int excludeConditional);
extern int Ov002_AiPickWeakNonPrioritySlot(int player, u32 mask);
extern int func_ov002_0228cf9c(int player, u32 mask, int limitTo1400);
extern int Ov002_AiPickDiscard(int player, Ov002AiFilter filter, int flag, int excludeFallback);
extern int Ov002_AiScoreCreatureSwapTarget(int player, int slotIndex);
extern int Ov002_AiScorePatricianTarget(int player, int slotIndex);
extern int Ov002_AiScoreLowAttackSlot(int player, int slotIndex);
extern void Ov002_AiCountInfernoRecklessSummonChoices(void *player, int slotIndex);
extern int Ov002_AiScoreByHandLevel(int player, int handIndex);
extern int Ov002_AiScoreOpposingHandCard(int player, int handIndex);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountInHand(int, int);
extern int Ov002_FindInHandById(int player, int);
typedef union {
    void (*effect)(void *, int);
    Ov002AiScore score;
} ScoreCallback;

/* The caller passes either a selection kind or a card ID. */

void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter) {
    int id;
    u32 mask;
    int slotOrIndex, opponent;

    AI_STATE.player = player;
    DUEL.selectionPlayer = player;
    mask = Ov002_AiGetTargetMask(filter);
    switch (policy) {
    case 1:
        opponent = 1 - player;
        slotOrIndex = func_ov002_0228ccb0(opponent, mask, 0);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(opponent, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        slotOrIndex = func_ov002_0228cf9c(player, mask, 0);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case 2:
    case 0x15dc:
    case D_D_DESIGNATOR:
    case GOOD_GOBLIN_HOUSEKEEPING:
        slotOrIndex = Ov002_AiPickDiscard(player, filter, 1, 0);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, HAND, slotOrIndex, AI_TARGET_ACTION);
            return;
        }
        break;
    case 3:
        slotOrIndex = Ov002_AiPickDiscard(player, filter, 0, 0);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, HAND, slotOrIndex, AI_TARGET_ACTION);
            return;
        }
        break;
    case PATRICIAN_OF_DARKNESS:
        slotOrIndex = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScorePatricianTarget);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case DARK_COFFIN:
    case PINEAPPLE_BLAST:
        opponent = 1 - player;
        slotOrIndex = func_ov002_0228ccb0(opponent, mask, 1);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(opponent, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        slotOrIndex = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case CREATURE_SWAP:
        slotOrIndex = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreCreatureSwapTarget);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        slotOrIndex = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case ECTOPLASMER:
        opponent = 1 - player;
        slotOrIndex = func_ov002_0228ccb0(opponent, mask, 0);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(opponent, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        slotOrIndex = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreLowAttackSlot);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case LAVA_GOLEM:
    case SPATIAL_COLLAPSE:
    case LIGHT_OF_JUDGMENT:
        opponent = 1 - player;
        slotOrIndex = func_ov002_0228ccb0(opponent, mask, 0);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(opponent, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        slotOrIndex = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case ANTE:
    case LEVEL_CONVERSION_LAB:
        slotOrIndex = Ov002_AiPickHandCardByScore(player, filter, Ov002_AiScoreByHandLevel);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, HAND, slotOrIndex, AI_TARGET_ACTION);
            return;
        }
        break;
    case MAGICAL_DIMENSION:
    case BEAST_SOUL_SWAP:
        slotOrIndex = Ov002_AiPickHandCardByStats(player, filter, 1, 1);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, HAND, slotOrIndex, AI_TARGET_ACTION);
            return;
        }
        break;
    case CONFISCATION:
    case THE_FORCEFUL_SENTRY:
    case EXCHANGE:
    case 0x14ab:
    case DRAGGED_DOWN_INTO_THE_GRAVE:
    case FENGSHENG_MIRROR:
    case SMOKE_GRENADE_OF_THE_THIEF:
    case TRAP_DUSTSHOOT:
    case SPIRITUAL_WATER_ART_AOI:
    case NEO_SPACIAN_AQUA_DOLPHIN:
        opponent = 1 - player;
        slotOrIndex = Ov002_AiPickHandCardByScore(opponent, filter, Ov002_AiScoreOpposingHandCard);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(opponent, HAND, slotOrIndex, AI_TARGET_ACTION);
            return;
        }
        break;
    case MAGICAL_MALLET: {
        Ov002CardWord *card;
        Ov002Player *state;
        u32 offset = (player & 1) * sizeof(Ov002Player);
        u32 i = 0;
        if (i < *(u32 *)(data_ov002_022cf098 + offset)) {
            state = &DUEL.players[player & 1];
            card = state->hand;
            do {
                id = card->id;
                if (func_ov002_0227c588(player, 1, id & 0xffff) == 0 &&
                        Card_GetDeckLimit(id) >= 3 && func_ov002_02281494(id, 0) == 0) {
                    Ov002_RecordSelectedAction(player, HAND, i, AI_TARGET_ACTION);
                    return;
                }
                i++;
                card++;
            } while (i < state->handCount);
        }
        Ov002_ClearSelectionAction();
        return;
    }
    case INFERNO_RECKLESS_SUMMON: {
        ScoreCallback cb;
        cb.effect = Ov002_AiCountInfernoRecklessSummonChoices;
        slotOrIndex = Ov002_AiPickSlotByScore(player, mask, cb.score);
        if (slotOrIndex >= 0) {
            Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    }
    case CELESTIAL_TRANSFORMATION:
        slotOrIndex = Ov002_AiPickHandCardByScore(player, filter, Ov002_AiScoreByHandLevel);
        if (Ov002_CountFaceUpCardsOf(player, SOITSU)) {
            /* This branch uses a count as an index. The Aitsu branch searches instead. */
            slotOrIndex = Ov002_CountInHand(player, DOITSU);
        }
        if (Ov002_CountFaceUpCardsOf(player, AITSU)) {
            slotOrIndex = Ov002_FindInHandById(player, KOITSU);
        }
        if (slotOrIndex >= 0 && filter(player, HAND, slotOrIndex)) {
            Ov002_RecordSelectedAction(player, HAND, slotOrIndex, AI_TARGET_ACTION);
            return;
        }
        break;
    }
    {
        int pass;
        for (pass = 0; pass < 2; pass++) {
            u32 i;
            Ov002Player *state;
            int side = player ^ (pass == 0);
            state = &DUEL.players[side & 1];
            u32 index = Ov002_Random(state->handCount);
            for (i = 0; i < state->handCount; i++) {
                index = _u32_div_f(index + 1, ((Ov002Player *)state)->handCount) >> 32;
                if (filter(side, HAND, index)) {
                    Ov002_RecordSelectedAction(side, HAND, index, AI_TARGET_ACTION);
                    return;
                }
            }
        }
    }
    opponent = 1 - player;
    slotOrIndex = Ov002_AiPickRandomSlot(opponent, mask);
    if (slotOrIndex >= 0) {
        Ov002_RecordSelectedAction(opponent, slotOrIndex, 0, AI_TARGET_ACTION);
        return;
    }
    slotOrIndex = Ov002_AiPickRandomSlot(player, mask);
    if (slotOrIndex < 0) {
        return;
    }
    Ov002_RecordSelectedAction(player, slotOrIndex, 0, AI_TARGET_ACTION);
}
