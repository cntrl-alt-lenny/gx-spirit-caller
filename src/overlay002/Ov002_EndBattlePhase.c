#include "game/ov002_battle.h"
#include "game/card_ids.h"
#include "game/card_text.h"
#include "game/ov002_card_search.h"
#include "game/ov002_counters.h"
#include "game/ov002_display_commands.h"
#include "game/ov002_events.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_queue_moves.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

#define ROW(p) (&DUEL.players[(p) & 1])

extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter,
        u16 value);
extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);

/* Ends the Battle Phase, one step of DUEL.battleStepState per call; 1 when it is over.
 * 0: the event. 1: monsters that turn to Defence Position after an attack, or lose marks or counters.
 * 2: Sword of Dragon's Soul. 3: 0x12a6 takes a destroyed monster from the Graveyard as an equip, one
 * per call. 4: 0x1415. 5: 0x1a95. 6-7: Magical Arm Shield and Magical Hats end.
 * 8: After the Struggle. 9: Helpoemer. Then Weather Report may start a second Battle Phase. */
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
                    Ov002_DestroySlotBySourceId(owner, slot, 1, SWORD_OF_DRAGONS_SOUL);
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
            Ov002_DestroySlotsBySourceCardId(1 - player, MAGICAL_HATS, slotMask);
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
                Ov002_DestroySlotsBySourceCardId(player, AFTER_THE_STRUGGLE, slotMask);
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
