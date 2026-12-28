#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

/* A card's word as the event details. */
typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 unk16 : 1;
    u32 unk17 : 1;
    u32 pad18 : 14;
} HatsEvent;

/* targets[0] starts as the chosen target: bits 5 to 13 hold its copy. */
typedef struct {
    u16 : 5;
    u16 copy : 9;
    u16 : 2;
} HatsTarget;

struct Record;

extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_SelectListCardByOrder(int order);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int idx, int arg3, int arg4);
extern void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int idx);
extern void Ov002_QueueShuffleMonsterSlots(unsigned player, unsigned mask);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSetTwoCardsDuringEnemyBattle(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_RecordEvent(int event, u32 details);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummon(int player, struct Record *card, int faceUp, int position,
        u32 sourceAndFlags);

/* Puts two cards from the deck beside the target, all face down, and shuffles their zones. With
 * Light of Intervention the target is not turned face down and the two come face up.
 * targets[0] to [2] are the three zones and targets[4] the target's copy. EFFECTS.targetIndex
 * counts the cards placed and EFFECTS.dieAttempt keeps the target's face and position. */
int Ov002_ResolveMagicalHats(Ov002Effect *effect, Ov002Effect *context) {
    HatsEvent details;
    int packed, count, slot;
    int i, j, event;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case 128:
        if (!Ov002_CanActivateSetTwoCardsDuringEnemyBattle(effect, context)) {
            return 0;
        }
        if (!Ov002_IsTargetStillThere(effect, 0, 0)) {
            return 0;
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) < 2) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 110;
        }
        effect->targets[4] = ((HatsTarget *)&effect->targets[0])->copy;
        packed = Ov002_GetTargetSlot(effect, 0);
        effect->targets[0] = (u8)((u16)packed >> 8);
        return 126;
    case 126:
        Ov002_ShowPrompt(effect->player, 32);
        return 125;
    case 125:
        Ov002_OpenCardList(effect->player, 8, effect->id, 0);
        return 124;
    case 124:
        slot = effect->targets[0];
        EFFECTS.dieAttempt = DUEL.players[effect->player & 1].slots[slot].active +
                (DUEL.players[effect->player & 1].slots[slot].value << 1);
        if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION)) {
            if (DUEL.players[effect->player & 1].slots[effect->targets[0]].value == 0) {
                Ov002_TryChangePosition(effect, effect->player, effect->targets[0], 0, 0);
            }
        } else {
            Ov002_TrySetFaceDownDefence(effect, effect->player, effect->targets[0]);
        }
        EFFECTS.targetIndex = 0;
        return 123;
    case 123:
        count = EFFECTS.targetIndex;
        if (count < 2) {
            slot = Ov002_FindFreeMonsterZone(effect->player);
            Ov002_SelectListCardByOrder(count + 1);
            Ov002_QueueWait(15);
            Ov002_StartSpecialSummon(effect->player,
                    (struct Record *)Ov002_GetChosenListCard(), 0, 1, 0);
            effect->targets[count + 1] = slot;
            EFFECTS.targetIndex++;
            return 123;
        }
        EFFECTS.targetIndex = 0;
        return 122;
    case 122:
        for (i = 0; i < 3; i++) {
            Ov002_QueueAddSlotEffect(effect->player, effect->targets[i], effect->id, 1, 0);
        }
        return 121;
    case 121:
        Ov002_QueueShuffleMonsterSlots(effect->player,
                (1 << effect->targets[0]) | (1 << effect->targets[1]) |
                        (1 << effect->targets[2]));
        return 120;
    case 120:
        Ov002_BeginEventGroup();
        for (j = 0; j < 3; j++) {
            slot = effect->targets[j];
            details.player = effect->player;
            details.slot = slot;
            details.faceUp = DUEL.players[effect->player & 1].slots[slot].active;
            details.position = DUEL.players[effect->player & 1].slots[slot].value;
            details.copy = DUEL.players[effect->player & 1].slots[slot].card.index * 2 +
                    DUEL.players[effect->player & 1].slots[slot].card.player;
            details.unk16 = 0;
            details.unk17 = 0;
            if (details.copy == effect->targets[4]) {
                if (EFFECTS.dieAttempt != details.faceUp + (details.position << 1)) {
                    event = 0;
                    if (details.faceUp != (EFFECTS.dieAttempt & 1)) {
                        if (!details.faceUp) {
                            event = 9;
                        }
                    } else {
                        event = 11;
                    }
                    if (event) {
                        Ov002_RecordEvent((u16)event, *(u32 *)&details);
                    }
                }
            } else {
                Ov002_RecordEvent(8, *(u32 *)&details);
            }
        }
        Ov002_EndEventGroup();
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    case 110:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
