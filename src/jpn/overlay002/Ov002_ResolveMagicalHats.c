#include "../game/ov002_summon.h"
#include "../game/ov002_event_detail.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_SelectListCardByOrder(int order);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot,
        int toggleFace, int minFlipKind);
extern void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSetTwoCardsDuringEnemyBattle(Ov002Effect *self, Ov002Effect *unused1);
extern void Ov002_RecordEvent(int event, u32 details);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp,
        int position, u32 sourceAndFlags);

/* Save the target's copy and position before shuffling the three zones.
 * The two Deck cards get summon events. Only a change to the target can give it an event. */
int Ov002_ResolveMagicalHats(Ov002Effect *effect, Ov002Effect *context) {
    Ov002SummonEvent details;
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
        effect->targets[4] = effect->packedTargets[0].copy;
        packed = Ov002_GetTargetSlot(effect, 0);
        effect->targets[0] = (u8)((u16)packed >> 8);
        return 126;
    case 126:
        Ov002_ShowPrompt(effect->player, 32);
        return 125;
    case 125:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_TWO, effect->id, 0);
        return 124;
    case 124:
        slot = effect->targets[0];
        EFFECTS.dieAttempt = DUEL.players[effect->player & 1].slots[slot].faceUp +
                (DUEL.players[effect->player & 1].slots[slot].battlePosition << 1);
        if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION)) {
            if (DUEL.players[effect->player & 1].slots[effect->targets[0]].battlePosition == 0) {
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
                    Ov002_GetChosenListCard(), 0, SUMMON_DEFENCE, 0);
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
            details.faceUp = DUEL.players[effect->player & 1].slots[slot].faceUp;
            details.position = DUEL.players[effect->player & 1].slots[slot].battlePosition;
            details.copy = DUEL.players[effect->player & 1].slots[slot].card.index * 2 +
                    DUEL.players[effect->player & 1].slots[slot].card.player;
            details.opposingSide = 0;
            details.flag17 = 0;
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
