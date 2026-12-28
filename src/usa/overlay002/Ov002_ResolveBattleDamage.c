#include "../game/ov002_effect.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern Ov002BattleDamage gOv002_BattleDamage[];
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern int Ov002_QueueDestroyCardInBattleBuffer(Ov002Effect *effect, int battleSide);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_ApplyBattleDamage(Ov002BattleDamage *damage);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Offer damage events before applying the two pending amounts and checking the target. */
int Ov002_ResolveBattleDamage(int player) {
    Ov002BattleCard *attacker = &gOv002_BattleSides[player];
    int other = BATTLE.other;
    Ov002BattleCard *target = &gOv002_BattleSides[1 - player];
    int i;

    switch (DUEL.battleStepState) {
    case 0:
        /* The short route in request 20 skips the pre-damage event. */
        if (BATTLE.shortRoute == 0) {
            DamageEvent event;

            Ov002_BeginEventGroup();
            for (i = 0; i < 2; i++) {
                u32 amount = BATTLE.damage[i].amount;

                if (amount != 0) {
                    if (amount > MAX_DAMAGE) {
                        amount = MAX_DAMAGE;
                    }
                    event.bits.amount = amount;
                    event.bits.source = BATTLE.damage[i].source;
                    event.bits.slot = BATTLE.damage[i].slot;
                    event.bits.target = BATTLE.damage[i].target;
                    event.bits.targetSlot = BATTLE.damage[i].targetSlot;
                    Ov002_RecordEvent(EVENT_BEFORE_DAMAGE, event.packed);
                }
            }
            Ov002_EndEventGroup();
        }
        DUEL.battleStepState++;
        return 0;

    case 1:
        DUEL.battleStepState++;
        return 0;

    case 2:
        Ov002_BeginEventGroup();
        switch (attacker->id) {
        case SATELLITE_CANNON:
            if (Ov002_IsBattleCardEffectEnabled(attacker)) {
                Ov002_QueueRemoveSlotEffect(player, BATTLE.slot, SATELLITE_CANNON, 1);
            }
            break;
        case ROCKET_WARRIOR:
            if (BATTLE.direct == 0 && DUEL.turnPlayer == player && DUEL.phase == BATTLE_PHASE &&
                    target->destroy == 0) {
                Ov002_TryTriggerEffect(DAMAGE_TRIGGER(player, BATTLE.slot, attacker->id),
                        (u16)attacker->packed, 0);
            }
            break;
        }
        if (target->destroy != 0 && player != other && BATTLE.savedSlots[1].card.id != 0) {
            switch (attacker->id) {
            case TIMEATER:
            case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
            case ELEMENT_DRAGON:
            case 0x1826:
            case 0x1861:
            case 0x19d3:
            case RUIN_QUEEN_OF_OBLIVION:
            case 0x1a93:
                Ov002_TryTriggerEffect(DAMAGE_TRIGGER(player, BATTLE.slot, attacker->id),
                        (u16)attacker->packed, 0);
                break;
            }
        }
        if (attacker->destroy != 0 && player != other && BATTLE.savedSlots[0].card.id != 0 &&
                target->id == TIMEATER) {
            Ov002_TryTriggerEffect(DAMAGE_TRIGGER(other, BATTLE.otherSlot, target->id),
                    (u16)target->packed, 0);
        }
        for (i = 0; i < 2; i++) {
            Ov002_ApplyBattleDamage(&gOv002_BattleDamage[i]);
        }
        for (i = 0; i < 2; i++) {
            int effectPlayer = DUEL.turnPlayer ^ i;
            int amount = Ov002_GetSlotEffectValue(effectPlayer, PLAYER_EFFECTS, 0x1589);

            if (amount > 0) {
                Ov002_QueueLoseLifePointsByEffect(1 - effectPlayer, amount, 1, 0x1589);
            }
        }
        if (BATTLE.direct == 0 && Ov002_IsBattleCardEffectEnabled(target)) {
            switch (target->id) {
            case BERSERK_GORILLA:
                if (target->mode != 0) {
                    if (target->destroy != 0) {
                        Ov002Effect request = {0};

                        request.player = (u16)other;
                        Ov002_QueueDestroyCardInBattleBuffer(&request, 1);
                    } else {
                        Ov002_DestroySlotByCardId(other, BATTLE.otherSlot, 0, 0);
                    }
                }
                break;
            case REFLECT_BOUNDER:
                if (target->mode == 0 && player != other) {
                    if (target->destroy != 0) {
                        Ov002Effect request = {0};

                        request.id = target->id;
                        request.player = (u16)other;
                        Ov002_QueueDestroyCardInBattleBuffer(&request, 1);
                    } else {
                        Ov002_DestroySlotByCardId(other, BATTLE.otherSlot, 0, 0);
                    }
                }
                break;
            }
        }
        Ov002_EndEventGroup();
        DUEL.battleStepState++;
        return 0;
    }
    return 1;
}
