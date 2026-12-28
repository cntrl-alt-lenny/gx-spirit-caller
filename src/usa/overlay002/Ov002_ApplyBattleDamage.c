#include "../game/ov002_battle.h"
#include "game/card_ids.h"

#define CARD(p, s) SLOT(p, s).card

extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);
extern u16 Ov002_GetCaptureSource(int side, int slot);
extern u16 Ov002_FindAttachedUnion(int player, int slot, int requireActive);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter,
        u16 value);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Queue one nonzero hit and check effects on the source, the target and both back rows. */
void Ov002_ApplyBattleDamage(Ov002BattleDamage *damage) {
    int i, j, player;
    int fromAttacker = 0;
    int sourceSide = BATTLE.player;
    int target;
    int id;
    Ov002BattleCard *sourceCard;
    /* The event must be read through its address to keep the original packed loads. */
    DamageEvent event;
    u32 amount;

    if (damage->source == sourceSide && damage->slot == BATTLE.slot) {
        fromAttacker = 1;
    }
    if (fromAttacker == 0) {
        sourceSide = 1 - sourceSide;
    }
    sourceCard = &gOv002_BattleSides[sourceSide];
    target = damage->target;
    id = sourceCard->id;
    amount = damage->amount;
    if (amount == 0) {
        return;
    }
    if (amount > MAX_DAMAGE) {
        amount = MAX_DAMAGE;
    }
    event.bits.amount = amount;
    event.bits.source = damage->source;
    event.bits.slot = damage->slot;
    event.bits.target = damage->target;
    event.bits.targetSlot = damage->targetSlot;
    event.bits.direct = BATTLE.direct;
    Ov002_QueueCommand((u16)((target ? SECOND_PLAYER : 0) | DUEL_CMD_LOSE_LIFE_POINTS),
            (u16)event.bits.amount,
            1, (u16)id);
    if (event.bits.source != event.bits.target) {
        switch (id) {
        case SILENT_SWORDSMAN_LV5:
            if (BATTLE.direct != 0) {
                Ov002_QueueAddSlotEffect(damage->source, damage->slot, SILENT_SWORDSMAN_LV5, 0x22, 0);
            }
            break;
        case SPIRIT_REAPER:
        case 0x1598:
        case 0x15d0:
        case RAGING_FLAME_SPRITE:
        case 0x19cf:
        case 0x1a1f:
            if (BATTLE.direct == 0) {
                break;
            }
            /* Fall through for a direct hit. */
        case 0x178c:
        case 0x15de:
        case YATA_GARASU:
        case 0x1501:
        case 0x1502:
        case 0x1504:
        case 0x1506:
        case WHITE_MAGICAL_HAT:
        case MASKED_SORCERER:
        case THE_BISTRO_BUTCHER:
        case DRILL_BUG:
        case AIRKNIGHT_PARSHATH:
        case MUCUS_YOLK:
        case KYCOO_THE_GHOST_DESTROYER:
        case VAMPIRE_LORD:
        case DARK_SCORPION_BURGLARS:
        case DON_ZALOOG:
        case TOON_MASKED_SORCERER:
        case TOON_GEMINI_ELF:
        case 0x15b9:
        case CLIFF_THE_TRAP_REMOVER:
        case DARK_SCORPION_CHICK_THE_YELLOW:
        case DARK_SCORPION_GORG_THE_STRONG:
        case DARK_SCORPION_MEANAE_THE_THORN:
        case 0x168b:
        case SASUKE_SAMURAI_3:
        case 0x1746:
        case 0x178a:
        case 0x183c:
        case 0x1891:
        case 0x1967:
        case 0x19ca:
        case 0x1b4f: {
            int source = damage->source;
            Ov002Slot *slots = DUEL.players[source & 1].slots;

            Ov002_TryTriggerEffect(DAMAGE_TRIGGER(source, damage->slot, id),
                    (u16)COPY(slots[damage->slot].card), *(u32 *)&event);
            break;
        }
        case GAIA_THE_DRAGON_CHAMPION:
            if (event.bits.direct == 0 && BATTLE.sides[1 - damage->source].mode != 0) {
                for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
                    if (Ov002_IsCardActiveAt(1 - target, i, SPIRAL_SPEAR_STRIKE) != 0) {
                        Ov002_TryTriggerEffect(DAMAGE_TRIGGER(1 - target, i, CARD(1 - target, i).id),
                                (u16)COPY(CARD(1 - target, i)), *(u32 *)&event);
                    }
                }
            }
            break;
        }
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            if (Ov002_IsCardActiveAt(1 - target, i, ROBBIN_GOBLIN) != 0) {
                Ov002_TryTriggerEffect(DAMAGE_TRIGGER(1 - target, i, CARD(1 - target, i).id),
                        (u16)COPY(CARD(1 - target, i)), *(u32 *)&event);
            }
        }
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            if (Ov002_IsCardActiveAt(1 - target, i, ROBBIN_ZOMBIE) != 0) {
                Ov002_TryTriggerEffect(DAMAGE_TRIGGER(1 - target, i, CARD(1 - target, i).id),
                        (u16)COPY(CARD(1 - target, i)), *(u32 *)&event);
            }
        }
    }
    if (Ov002_SlotHasEffectValue(damage->source, damage->slot, THE_SECRET_OF_THE_BANDIT,
            event.bits.target) != 0) {
        Ov002_TryTriggerEffect(((u32)(1 - event.bits.target) << 31 & 0x80000000) |
                0x1e500000 | THE_SECRET_OF_THE_BANDIT, 0, *(u32 *)&event);
    }
    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
        if (Ov002_IsCardActiveAt(1 - target, i, CESTUS_OF_DAGLA) != 0 &&
                Ov002_HasAttachmentFromSlot(1 - target, i, damage->source, damage->slot) != 0) {
            Ov002_TryTriggerEffect(DAMAGE_TRIGGER(1 - target, i, CARD(1 - target, i).id),
                    (u16)COPY(CARD(1 - target, i)), *(u32 *)&event);
        }
    }
    if (sourceCard->type == 11) {
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            if (Ov002_IsCardActiveAt(1 - target, i, POISON_FANGS) != 0) {
                Ov002_TryTriggerEffect(DAMAGE_TRIGGER(1 - target, i, CARD(1 - target, i).id),
                        (u16)COPY(CARD(1 - target, i)), *(u32 *)&event);
            }
        }
    }
    {
        int slot;
        int attachment = Ov002_FindAttachedUnion(damage->source, damage->slot, 1);

        if (attachment != 0xffff) {
            player = (u8)attachment;
            slot = (u8)(attachment >> 8);
            switch (CARD(player, slot).id) {
            case 0x15d6:
            case 0x15d7:
                if (player != event.bits.target) {
                    Ov002_TryTriggerEffect(DAMAGE_TRIGGER(player, slot, CARD(player, slot).id),
                            (u16)COPY(CARD(player, slot)), *(u32 *)&event);
                }
                break;
            }
        }
    }
    if ((SLOT(damage->target, damage->targetSlot).flags >> 6 & 1) == 0 &&
            Ov002_GetSlotCardId(damage->target, damage->targetSlot) == RELINQUISHED &&
            Ov002_GetCaptureSource(damage->target, damage->targetSlot) != 0xffff) {
        Ov002Slot *slots = DUEL.players[damage->target & 1].slots;

        Ov002_QueueCardActivation(damage->target, damage->targetSlot,
                            COPY(slots[damage->targetSlot].card));
        Ov002_QueueLoseLifePointsByEffect(1 - damage->target, event.bits.amount, 1, RELINQUISHED);
    }
    if (BATTLE.direct != 0) {
        for (j = 0; j < 2; j++) {
            int i;
            player = DUEL.turnPlayer ^ j;
            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
                if (Ov002_IsCardActiveAt(player, i, DES_COUNTERBLOW) != 0) {
                    Ov002_TryTriggerEffect(DAMAGE_TRIGGER(player, i, DES_COUNTERBLOW),
                            (u16)COPY(CARD(player, i)), *(u32 *)&event);
                }
            }
        }
    }
    for (j = 0; j < 2; j++) {
        int i;
        player = DUEL.turnPlayer ^ j;
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            if (Ov002_IsCardActiveAt(player, i, BEGONE_KNAVE) != 0) {
                Ov002_TryTriggerEffect(DAMAGE_TRIGGER(player, i, BEGONE_KNAVE),
                        (u16)COPY(CARD(player, i)), *(u32 *)&event);
            }
        }
    }
    Ov002_RecordEvent(EVENT_DAMAGE, *(u32 *)&event);
}
