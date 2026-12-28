#include "../game/ov002_battle.h"
#include "game/card_ids.h"

/* Direct array indexing changes the loads when the target is revealed. */
#define INDEXED_SLOT(p, s) \
    (*(Ov002Slot *)((char *)&DUEL + PLAYER_OFFSET(p) + 0x30 + SLOT_OFFSET(s)))
#define SLOT_COPY(p, s) COPY(INDEXED_SLOT(p, s).card)

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter,
        u16 value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueFlipCard(int player, int index, int checkFlip, int card, int extra);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueSetDuelFlag(int bit, int val);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);
extern int Ov002_HaveBattleParticipantsChanged(void);
extern int Ov002_GetBattleStatModifier(int cardId, int attacking);
extern void Ov002_RefreshBattleStats(int apply);

/* Enter the damage step. Check for effects before and after revealing the target. */
int Ov002_StartDamageStep(int player) {
    u32 locations;
    int attackerId, targetId, other;

    other = BATTLE.other;
    locations = (u16)((BATTLE.player & 0xff) | ((u8)BATTLE.slot << 8)) |
            ((u32)(u16)((other & 0xff) | ((u8)BATTLE.otherSlot << 8)) << 16);
    attackerId = Ov002_GetSlotCardId(BATTLE.player, BATTLE.slot);
    targetId = Ov002_GetSlotCardId(BATTLE.other, BATTLE.otherSlot);

    switch (DUEL.battleStepState) {
    case 0:
        Ov002_QueueSetDuelFlag(0, 1);
        Ov002_QueueSetPlayerFlag(player, 0x13, 1);
        Ov002_QueueCommand((u16)((BATTLE.player ? SECOND_PLAYER : 0) | DUEL_CMD_SET_ATTACK_USED),
                (u16)BATTLE.slot, 1, 0);
        BATTLE.revealedId = 0;
        DUEL.battleStepState++;
        return 0;

    case 1:
        Ov002_SaveAttackChoices(&gOv002_AttackSnapshot);
        if (Ov002_SlotHasEffectKind(0, PLAYER_EFFECTS, HERO_SPIRIT, 1) || Ov002_SlotHasEffectKind(1,
                PLAYER_EFFECTS, HERO_SPIRIT, 1)) {
            Ov002_QueueShowCardEffect(player, HERO_SPIRIT);
        }
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION)) {
            int opponent = 1 - player;

            if (Ov002_GetSlotEffectValue(opponent, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION) == -1) {
                Ov002_AddPlayerEffect(opponent, DIFFUSION_WAVE_MOTION, 1, (u16)(BATTLE.direct == 0));
            }
            if (BATTLE.direct == 0) {
                Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, DIFFUSION_WAVE_MOTION, 1, 0);
            }
        }
        {
            u32 flags = FLAGS(PLAYER_OFFSET(BATTLE.player), BATTLE.slot);
            u32 faceUp = ACTIVE(PLAYER_OFFSET(BATTLE.player), BATTLE.slot);

            if (EFFECT_ACTIVE(faceUp, flags)) {
                switch (attackerId) {
                case SPEAR_DRAGON:
                case 0x1993:
                    Ov002_QueueAddSlotEffect(BATTLE.player, BATTLE.slot,
                            EFFECT_KEY_SWITCH_TO_DEFENCE, 4, 0);
                    break;
                case GOBLIN_ATTACK_FORCE:
                case TOON_GOBLIN_ATTACK_FORCE:
                case GIANT_ORC:
                case 0x1912:
                case 0x1915:
                case DESTINY_HERO_DASHER:
                    Ov002_QueueAddSlotEffect(BATTLE.player, BATTLE.slot,
                            EFFECT_KEY_SWITCH_TO_DEFENCE, 2, 0);
                    break;
                case ASURA_PRIEST:
                case 0x1644:
                case ELEMENTAL_HERO_WILDEDGE:
                case CHIMERATECH_OVERDRAGON:
                case ULTIMATE_TYRANNO:
                    if (Ov002_GetSlotEffectValue(player, BATTLE.slot, EFFECT_KEY_MULTI_ATTACK) == -1) {
                        Ov002_QueueAddSlotEffect(player, BATTLE.slot, EFFECT_KEY_MULTI_ATTACK, 1,
                                (u16)(BATTLE.direct == 0));
                    }
                    if (BATTLE.direct == 0) {
                        Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)((player & 0xff) |
                                ((u8)BATTLE.slot << 8)), 8, 0);
                    }
                    break;
                }
            }
        }
        if (BATTLE.shortRoute == 0 && Ov002_IsSlotFaceUpWithoutFlags1Or2(BATTLE.player, BATTLE.slot)) {
            switch (attackerId) {
            case SASUKE_SAMURAI:
            case 0x15e0:
            case MYSTIC_SWORDSMAN_LV2:
            case MYSTIC_SWORDSMAN_LV4:
            case NINJA_GRANDMASTER_SASUKE:
            case MYSTIC_SWORDSMAN_LV6:
            case SASUKE_SAMURAI_4:
            case 0x1963:
            case 0x19c2:
                if (BATTLE.direct == 0) {
                    Ov002_TryTriggerEffect(BATTLE_TRIGGER(BATTLE.player, BATTLE.slot, attackerId),
                            (u16)SLOT_COPY(BATTLE.player, BATTLE.slot), locations);
                }
                break;
            }
        }
        if (BATTLE.direct == 0 && BATTLE.shortRoute == 0 && Ov002_IsSlotFaceUpWithoutFlags1Or2(BATTLE.other,
                BATTLE.otherSlot) && targetId == SASUKE_SAMURAI_4) {
            Ov002_TryTriggerEffect(SLOT_TRIGGER(BATTLE.other, BATTLE.otherSlot, targetId),
                    (u16)SLOT_COPY(BATTLE.other, BATTLE.otherSlot), locations);
        }
        DUEL.battleStepState++;
        return 0;

    case 2:
        if (Ov002_HaveBattleParticipantsChanged()) {
            DUEL.battleStep = FINISH_ATTACK;
            DUEL.battleStepState = 0;
            return 0;
        }
        if (BATTLE.direct == 0) {
            if (ACTIVE(PLAYER_OFFSET(BATTLE.other), BATTLE.otherSlot) == 0) {
                Ov002_QueueFlipCard(BATTLE.other, BATTLE.otherSlot, 0, 0, 0);
                Ov002_QueueSendCardId(BATTLE.other,
                        INDEXED_SLOT(BATTLE.other, BATTLE.otherSlot).card.id);
                BATTLE.revealedId = INDEXED_SLOT(BATTLE.other, BATTLE.otherSlot).card.id;
            }
            if (targetId == BIG_SHIELD_GARDNA) {
                Ov002_QueueAddSlotEffect(BATTLE.other, BATTLE.otherSlot, (u16)targetId, 4, 0);
            }
        }
        DUEL.battleStepState++;
        return 0;

    case 3:
        Ov002_RefreshBattleStats(0);
        {
            int offset = PLAYER_OFFSET(player);
            int index = SLOT_OFFSET(BATTLE.slot);
            u32 flags = *(u32 *)(gOv002_Duel_SlotFlags + offset + index);
            u32 faceUp = *(u16 *)(gOv002_Duel_SlotActive + offset + index);

            if (EFFECT_ACTIVE(faceUp, flags)) {
                int id = Ov002_GetSlotCardId(player, BATTLE.slot);
                int modifier = Ov002_GetBattleStatModifier(id, 1);

                if (modifier != NO_MODIFIER_RULE) {
                    if (modifier) {
                        Ov002_QueueCardActivation(player, BATTLE.slot, SLOT_COPY(player, BATTLE.slot));
                        Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)id, 4, (u16)(short)modifier);
                    } else {
                        Ov002_QueueRemoveSlotEffect(player, BATTLE.slot, id, 1);
                    }
                }
            }
        }
        if (BATTLE.direct == 0) {
            int offset = PLAYER_OFFSET(other);
            int index = SLOT_OFFSET(BATTLE.otherSlot);
            u32 flags = *(u32 *)(gOv002_Duel_SlotFlags + offset + index);
            u32 faceUp = *(u16 *)(gOv002_Duel_SlotActive + offset + index);

            if (EFFECT_ACTIVE(faceUp, flags)) {
                int id = Ov002_GetSlotCardId(other, BATTLE.otherSlot);
                int modifier = Ov002_GetBattleStatModifier(id, 0);

                if (modifier != NO_MODIFIER_RULE) {
                    if (modifier) {
                        if (id == 0x1621) {
                            Ov002_QueueCardActivation(other, BATTLE.otherSlot, SLOT_COPY(other,
                                    BATTLE.otherSlot));
                            Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)id, 4, 0);
                        } else {
                            Ov002_QueueCardActivation(other, BATTLE.otherSlot, SLOT_COPY(other,
                                    BATTLE.otherSlot));
                            Ov002_QueueAddSlotEffect(other, BATTLE.otherSlot, (u16)id, 4,
                                    (u16)(short)modifier);
                        }
                    } else {
                        Ov002_QueueRemoveSlotEffect(other, BATTLE.otherSlot, id, 1);
                    }
                }
            }
        }
        /* Request 20 skips the normal response window. */
        if (BATTLE.shortRoute != 0) {
            return 1;
        }
        if (BATTLE.direct == 0 && BATTLE.other != BATTLE.player) {
            if (BATTLE.shortRoute == 0 && Ov002_IsSlotFaceUpWithoutFlags1Or2(BATTLE.player, BATTLE.slot) &&
                    (attackerId == 0x1752 || attackerId == DRILLROID)) {
                Ov002_TryTriggerEffect(BATTLE_TRIGGER(BATTLE.player, BATTLE.slot, attackerId),
                        (u16)SLOT_COPY(BATTLE.player, BATTLE.slot), locations);
            }
            switch (targetId) {
            case BLAST_SPHERE:
            case 0x1370:
            case ANCIENT_LAMP:
            case ADHESIVE_EXPLOSIVE:
                if (BATTLE.revealedId == 0) {
                    break;
                }
                /* Fall through. */
            case 0x148a:
                Ov002_TryTriggerEffect(BATTLE_TRIGGER(BATTLE.other, BATTLE.otherSlot, targetId),
                        (u16)SLOT_COPY(BATTLE.other, BATTLE.otherSlot), locations);
                break;
            }
        }
        Ov002_RecordEvent(EVENT_BEFORE_CALCULATION, locations);
        DUEL.battleStepState++;
        return 0;
    }
    return 1;
}
