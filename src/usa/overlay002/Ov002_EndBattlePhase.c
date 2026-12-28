#include "../game/ov002_battle.h"
#include "game/card_ids.h"

#define ROW(p) (&DUEL.players[(p) & 1])

extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_IsTrapMonster(int player, int slot);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter,
        u16 value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);
extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind, int sourceId,
        int other);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);
extern unsigned int Ov002_DestroySlotsByCardId(int a, int b, int c);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Most scans start with the turn player. Some effects process one stored copy per call. */
int Ov002_EndBattlePhase(int player) {
    switch (DUEL.battleStepState) {
    case 0:
        Ov002_RecordEvent(EVENT_END_BATTLE, 0);
        DUEL.battleStepState++;
        return 0;

    case 1: {
        int i, owner, slot, id;
        Ov002Player *field;

        for (i = 0; i < 2; i++) {
            owner = DUEL.turnPlayer ^ i;
            field = ROW(owner);
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (EFFECT_ACTIVE(field->slots[slot].active, field->slots[slot].flags)) {
                    id = Ov002_GetSlotCardId(owner, slot);
                    switch (id) {
                    case GOBLIN_ATTACK_FORCE:
                    case TOON_GOBLIN_ATTACK_FORCE:
                    case GIANT_ORC:
                    case 0x1912:
                    case 0x1915:
                        if (Ov002_SlotHasEffect(owner, slot, EFFECT_KEY_SWITCH_TO_DEFENCE) &&
                                field->slots[slot].value == 0) {
                            Ov002_QueueRemoveSlotEffect(owner, slot, EFFECT_KEY_SWITCH_TO_DEFENCE, 1);
                            Ov002_QueueCardActivation(owner, slot, COPY(field->slots[slot].card));
                            Ov002_QueueChangePosition(owner, slot, 0, 0, id, 0);
                            Ov002_QueueAddSlotEffect(owner, slot, EFFECT_KEY_POSITION_LOCK, 0x22, 0);
                        }
                        break;
                    case 0x14d7:
                        if (Ov002_SlotHasEffect(owner, slot, id)) {
                            Ov002_QueueRemoveSlotEffect(owner, slot, id, 1);
                        }
                        break;
                    case 0x1983:
                        if (Ov002_SlotHasEffect(owner, slot, id) && Ov002_GetSlotSpellCounterCount(owner,
                                slot)) {
                            Ov002_QueueCardActivation(owner, slot, COPY(field->slots[slot].card));
                            Ov002_QueueChangeCappedCounters(owner, slot, -Ov002_GetSlotSpellCounterCount(owner, slot));
                        }
                        break;
                    case DESTINY_HERO_DASHER:
                        if (Ov002_SlotHasEffect(owner, slot, EFFECT_KEY_SWITCH_TO_DEFENCE) &&
                                field->slots[slot].value == 0) {
                            Ov002_QueueCardActivation(owner, slot, COPY(field->slots[slot].card));
                            Ov002_QueueChangePosition(owner, slot, 0, 0, id, 0);
                        }
                        break;
                    }
                }
            }
        }
        DUEL.battleStepState++;
        return 0;
    }

    case 2: {
        int i, owner, slot;

        for (i = 0; i < 2; i++) {
            owner = DUEL.turnPlayer ^ i;
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (Ov002_SlotHasEffect(owner, slot, SWORD_OF_DRAGONS_SOUL)) {
                    Ov002_QueueShowCardEffect(owner, SWORD_OF_DRAGONS_SOUL);
                    Ov002_DestroySlotByCardId(owner, slot, 1, SWORD_OF_DRAGONS_SOUL);
                }
            }
        }
        DUEL.battleStepState++;
        return 0;
    }

    case 3: {
        int i, copy, destination, freeSlot;
        u8 gravePlayer;
        int owner, slot, effectValue, location;

        for (i = 0; i < 2; i++) {
            owner = DUEL.turnPlayer ^ i;
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (Ov002_IsCardActiveAt(owner, slot, 0x12a6)) {
                    effectValue = Ov002_GetSlotEffectValue(owner, slot, 0x12a6);
                    if (effectValue >= 0) {
                        destination = effectValue & 1;
                        copy = effectValue / 2;
                        freeSlot = Ov002_FindFreeSpellZone(destination);
                        location = Ov002_FindCard(copy);
                        gravePlayer = (u8)location;
                        if (freeSlot >= 0 && (u8)((u16)location >> 8) == GRAVE) {
                            Ov002_QueueCardActivation(owner, slot, COPY(ROW(owner)->slots[slot].card));
                            Ov002_QueueMoveCopyToSlot((u8)gravePlayer, GRAVE, copy, destination,
                                    freeSlot, 1, 0);
                            Ov002_QueueLinkSlots(destination, (u16)((u8)destination |
                                    ((u8)freeSlot << 8)), (u16)((u8)owner | ((u8)slot << 8)), 12);
                        }
                        Ov002_QueueRemoveSlotEffect(owner, slot, 0x12a6, 0);
                        return 0;
                    }
                }
            }
        }
        DUEL.battleStepState++;
        /* Fall through. */
    }
    case 4: {
        int i;

        for (i = 0; i < 2; i++) {
            if (Ov002_SlotHasEffect(i, PLAYER_EFFECTS, 0x1415)) {
                if (Ov002_TryTriggerEffect((((u32)i << 31) & 0x80000000) | 0x501415, 0, 0) == 0) {
                    Ov002_QueueRemoveSlotEffect(i, PLAYER_EFFECTS, 0x1415, 0);
                }
                return 0;
            }
        }
        DUEL.battleStepState++;
        /* Fall through. */
    }
    case 5: {
        int i, owner, slot, effectValue;

        for (i = 0; i < 2; i++) {
            owner = DUEL.turnPlayer ^ i;
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (Ov002_IsCardActiveAt(owner, slot, 0x1a95)) {
                    effectValue = Ov002_GetSlotEffectValue(owner, slot, 0x1a95);
                    if (effectValue >= 0) {
                        Ov002_TryTriggerEffect(SLOT_TRIGGER(owner, slot, 0x1a95),
                                (u16)COPY(ROW(owner)->slots[slot].card), effectValue);
                        Ov002_QueueRemoveSlotEffect(owner, slot, 0x1a95, 0);
                        return 0;
                    }
                }
            }
        }
        DUEL.battleStepState++;
        /* Fall through. */
    }
    case 6: {
        Ov002Slot *entry;
        int i, owner, slot;

        for (i = 0; i < 2; i++) {
            owner = DUEL.turnPlayer ^ i;
            entry = ROW(owner)->slots;
            for (slot = 0; slot < MONSTER_SLOTS; slot++, entry++) {
                if (entry->card.id) {
                    Ov002_QueueRemoveSlotEffect(owner, slot, MAGICAL_ARM_SHIELD, 1);
                }
            }
        }
        DUEL.battleStepState++;
        return 0;
    }

    case 7: {
        int slotMask = 0, i;
        Ov002Slot *entry;
        int bit, owner, slot;

        for (i = 0; i < 2; i++) {
            owner = DUEL.turnPlayer ^ i;
            entry = ROW(owner)->slots;
            bit = owner << 4;
            for (slot = 0; slot < MONSTER_SLOTS; slot++, entry++, bit++) {
                if (entry->card.id && !Card_IsMonster(entry->card.id) && !Ov002_IsTrapMonster(owner,
                        slot) && Ov002_SlotHasEffect(owner, slot, MAGICAL_HATS)) {
                    slotMask |= 1 << bit;
                }
            }
        }
        if (slotMask) {
            Ov002_DestroySlotsByCardId(1 - player, MAGICAL_HATS, slotMask);
            return 0;
        }
        DUEL.battleStepState++;
        /* Fall through. */
    }
    case 8: {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, AFTER_THE_STRUGGLE)) {
            int slotMask = 0, i;
            Ov002Slot *entry;
            int bit, owner, slot;

            for (i = 0; i < 2; i++) {
                owner = DUEL.turnPlayer ^ i;
                entry = ROW(owner)->slots;
                bit = owner << 4;
                for (slot = 0; slot < MONSTER_SLOTS; slot++, entry++, bit++) {
                    if (entry->card.id && Ov002_SlotHasEffect(owner, slot, AFTER_THE_STRUGGLE)) {
                        slotMask |= 1 << bit;
                    }
                }
            }
            if (slotMask) {
                Ov002_QueueShowCardEffect(player, AFTER_THE_STRUGGLE);
                Ov002_DestroySlotsByCardId(player, AFTER_THE_STRUGGLE, slotMask);
            }
        }
        DUEL.battleStepState++;
        return 0;
    }

    case 9: {
        int owner = 1 - player;
        Ov002CardWord *entry;
        int event;
        Ov002Player *field;
        u32 i;

        i = 0;
        if (ROW(owner)->graveCount > i) {
            field = ROW(owner);
            entry = field->grave;
            event = (((u32)owner << 31) & 0x80000000) | 0x4e0000 | HELPOEMER;
            do {
                if (entry->id == HELPOEMER) {
                    if (Ov002_TryTriggerEffect(event, (u16)COPY_AT(entry), 0)) {
                        return 0;
                    }
                }
                i++;
                entry++;
            } while (i < field->graveCount);
        }
        DUEL.battleStepState++;
        return 0;
    }
    default:
        Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, THE_DARK_DOOR, 1);
        if (!Ov002_SlotHasEffect(player, PLAYER_EFFECTS, WEATHER_REPORT)) {
            return 1;
        }
        Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, WEATHER_REPORT, 1);
        DUEL.battleStep = START_BATTLE;
        DUEL.battleStepState = 0;
        return 0;
    }
}
