#include "../game/ov002_summon.h"
#include "../game/ov002_battle.h"
#include "game/ov002_core.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Card_IsBatteryman(int card);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueChangeUncappedCounters(int a, int b, int c);
extern int Ov002_TributeOwnSlots(int player, int mask);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern void Ov002_TriggerMysteriousPuppeteer(int summonPlayer, int summonSlot);
extern void Ov002_ApplyRoyalWritOfTaxation(int cardId);
extern int Ov002_RunSummonResponseEvent(int event);
extern int Ov002_AiChooseSummonPosition(int player, int cardId, int faceUp, int tributeCount,
        u16 *tributes, int specialSummon);

int Ov002_RunNormalSummonOrSet(void) {
    Ov002Selection *summon = &SUMMON;
    Ov002SummonEvent event;
    int uniqueSlots[3];
    int stats[11];
    int slotIndex, distinctCount, player, location, secondLocation;
    int attack, secondAttack;
    u32 slotFlags;
    int faceUp;
    Ov002Slot *monster;

    switch (SUMMON.phase) {
    case 0:
        if (summon->position == ASK_POSITION) {
            if (PLAYER_TYPE[summon->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = Ov002_AiChooseSummonPosition(summon->player, summon->card,
                        summon->faceUp, summon->count, summon->list, 0);
            } else {
                Ov002_AskForCardPosition(0xf7, summon->copy, summon->faceUp);
            }
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int i;
        int tributeMask;
        if (summon->position == ASK_POSITION) {
            summon->position = DUEL.dialogResult;
            if (summon->position == SUMMON_ATTACK) {
                summon->faceUp = 1;
            }
        }
        if (summon->faceUp) {
            Ov002_QueueCommand(
                    (summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SEND_SUMMON_NOTICE,
                    summon->card, summon->position, summon->count);
        }
        tributeMask = 0;
        summon->distinct = 0;
        for (i = 0; i < summon->count; i++) {
            location = summon->list[i];
            Ov002_QueueCommand(
                    ((location & 0xff) ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_TRIBUTE_SLOT,
                    (u8)(location >> 8), 0, 0);
            if (i == 0 || summon->list[i] != summon->list[i - 1]) {
                summon->distinct++;
            }
        }
        for (i = 0; i < summon->count; i++) {
            u16 tribute = summon->list[i];
            int slot = tribute >> 8;
            int tributePlayer = tribute;
            tributeMask |= 1 << ((u8)slot + ((u8)tributePlayer << 4));
            /* Repeating a slot spends another tribute without removing a second monster. */
            if (i > 0 && summon->list[i] == summon->list[i - 1]) {
                Ov002_QueueShowCardEffect(summon->player, DUEL.players[(u8)summon->list[i] & 1]
                                                                  .slots[(u8)(summon->list[i] >> 8)]
                                                                  .card.id);
            }
        }
        Ov002_TributeOwnSlots(summon->player, tributeMask);
        Ov002_QueueCommand(
                (summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_PLACE_MONSTER_FROM_HAND,
                summon->card,
                (summon->player & 1) | ((summon->slot & 31) << 1) | ((summon->faceUp & 1) << 14) |
                        ((summon->position & 1) << 15),
                summon->copy * 2 + summon->flag2);
        distinctCount = 0;
        for (i = 0; i < summon->count; i++) {
            if (i == 0 || summon->list[i] != summon->list[i - 1]) {
                uniqueSlots[distinctCount++] = summon->list[i];
            }
        }
        switch (summon->card) {
        case THE_WINGED_DRAGON_OF_RA:
            if (summon->faceUp && distinctCount == 3) {
                int i, defence, attack;
                attack = 0;
                defence = 0;
                for (i = 0; i < distinctCount; i++) {
                    location = uniqueSlots[i];
                    Ov002_ComputeCardStats((u8)location, (u8)((u16)location >> 8),
                            (Ov002CardStats *)stats);
                    attack += stats[7];
                    defence += stats[8];
                }
                if (defence > 0xffff) {
                    defence = 0xffff;
                }
                if (attack > 0xffff) {
                    attack = 0xffff;
                }
                Ov002_QueueSetSlotCounter(
                        summon->player, summon->slot, (u16)attack | ((u16)defence << 16));
            }
            break;
        case 0x164f:
            if (distinctCount >= 1) {
                location = uniqueSlots[0];
                monster = &SLOT((u8)location, (u8)((u16)location >> 8));
                Ov002_QueueAddSlotEffect(summon->player, summon->slot, (u16)summon->card, 5,
                        (u16)(COPY(monster->card)));
            }
            break;
        case 0x1654:
            if (summon->faceUp && distinctCount == 2) {
                location = uniqueSlots[0];
                secondLocation = uniqueSlots[1];
                attack = Ov002_GetSlotBaseAttack((u8)location, (u8)((u16)location >> 8));
                secondAttack =
                        Ov002_GetSlotBaseAttack((u8)secondLocation, (u8)((u16)secondLocation >> 8));
                Ov002_QueueSetSlotCounter(summon->player, summon->slot, attack + secondAttack);
            }
            break;
        case 0x1688:
            if (summon->faceUp && distinctCount == 1) {
                location = uniqueSlots[0];
                attack = Ov002_GetSlotBaseAttack((u8)location, (u8)((u16)location >> 8));
                Ov002_QueueSetSlotCounter(summon->player, summon->slot, attack * 2);
            }
            break;
        case FUSILIER_DRAGON_THE_DUAL_MODE_BEAST:
        case 0x1864:
            if (summon->savedCard) {
                Ov002_QueueSetSlotCounter(summon->player, summon->slot, 1);
            }
            break;
        case 0x1a1d:
            if (summon->count && Card_IsBatteryman(DUEL.records[summon->refs[0]].id)) {
                Ov002_QueueSetSlotCounter(
                        summon->player, summon->slot, DUEL.records[summon->refs[0]].id * 10);
            }
            break;
        case 0x1a20:
            if (summon->count == 0) {
                Ov002_QueueAddSlotEffect(summon->player, summon->slot, (u16)summon->card, 5, 0);
            }
            break;
        case 0x1a21:
            if (distinctCount == 1) {
                Ov002_QueueAddSlotEffect(summon->player, summon->slot, (u16)summon->card, 5, 0);
            }
            break;
        case 0x1a30:
            if (summon->count) {
                location = summon->list[0];
                if (Ov002_SlotHasAttribute(
                            (u8)location, (u8)(location >> 8), Card_GetAttribute(summon->card))) {
                    Ov002_QueueSetSlotCounter(summon->player, summon->slot, 1);
                }
            }
            break;
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 2:
        if (!summon->faceUp) {
            SUMMON.phase = 9;
            return 0;
        }
        Ov002_QueueCommand((summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_SUMMON,
                summon->card, summon->slot, 0);
        SUMMON.phase = 3;
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return Ov002_RunSummonResponseEvent(RESPOND_NORMAL_SUMMON);
    case 8:
        if (SLOT(summon->player, summon->slot).card.id == 0) {
            return 1;
        }
        Ov002_QueueCommand(
                (summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_SUMMON_FLAGS,
                summon->slot, SUMMON.flags, summon->count);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 9: {
        int i, distinctCount;
        if (Ov002_UpdateDisabledSlotEffects()) {
            return 0;
        }
        for (i = 0; i < summon->count; i++) {
            int id = DUEL.records[summon->refs[i]].id;
            switch (id) {
            case 0x14ba:
                if ((summon->list[i] & 0xff) != summon->player) {
                    break;
                }
                if (Card_GetType(summon->card) != Card_GetType(id)) {
                    break;
                }
            case ZOLGA: {
                int owner, found;
                int copy = summon->refs[i];
                found = Ov002_FindCard(copy);
                owner = copy & 1;
                Ov002_TryTriggerEffect(
                        (((u32)owner << 31) & 0x80000000) |
                                (((u32)(summon->player != owner) << 24) & 0x1000000) | 0x400000 |
                                (((u32)(u8)((u16)found >> 8) << 16) & 0x1f0000) | (u16)id,
                        summon->refs[i], 0);
                break;
            }
            }
        }
        distinctCount = 0;
        for (i = 0; i < summon->count; i++) {
            if (i == 0 || summon->list[i] != summon->list[i - 1]) {
                distinctCount++;
            }
        }
        if (distinctCount >= 2) {
            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
                if (Ov002_IsCardActiveAt(summon->player, i, PRECIOUS_CARDS_FROM_BEYOND)) {
                    player = summon->player;
                    monster = &SLOT(player, i);
                    Ov002_TryTriggerEffect((((u32)player << 31) & 0x80000000) | 0x200000 |
                                                   (((u32)i << 16) & 0x1f0000) |
                                                   PRECIOUS_CARDS_FROM_BEYOND,
                            (u16)(COPY(monster->card)), 0);
                }
            }
        }
        {
            int player, slotIndex, i;
            for (i = 0; i < 2; i++) {
                player = DUEL.turnPlayer ^ i;
                for (slotIndex = FIRST_BACK_ROW; slotIndex <= FIELD_SLOT - 1; slotIndex++) {
                    if (Ov002_IsCardActiveAt(player, slotIndex, ANCIENT_GEAR_CASTLE)) {
                        Ov002_QueueChangeUncappedCounters(player, slotIndex, 1);
                    }
                }
            }
        }
        if (summon->faceUp) {
            Ov002_TriggerMysteriousPuppeteer(summon->player, summon->slot);
            Ov002_ApplyRoyalWritOfTaxation(summon->card);
            if (Ov002_IsSlotFaceUpWithoutFlags1Or2(summon->player, summon->slot)) {
                event.player = summon->player;
                event.slot = summon->slot;
                event.faceUp = 1;
                event.position = summon->position;
                monster = &SLOT(summon->player, summon->slot);
                event.copy = COPY(monster->card);
                event.opposingSide = 0;
                event.flag17 = (SUMMON.flags & SUMMON_FLAG_0) > 0;
                event.distinct = summon->distinct;
                switch (summon->card) {
                case MOISTURE_CREATURE:
                case GILFORD_THE_LIGHTNING:
                    if (summon->count < 3) {
                        break;
                    }
                case 0x156a:
                case 0x158b:
                case 0x172d:
                case 0x1737:
                case ZABORG_THE_THUNDER_MONARCH:
                case MOBIUS_THE_FROST_MONARCH:
                case THESTALOS_THE_FIRESTORM_MONARCH:
                case GRANMARG_THE_ROCK_MONARCH:
                case 0x1864:
                case 0x18e0:
                case DES_FROG:
                case 0x1a1d:
                case 0x1a0a:
                case 0x1a30:
                    if (!summon->count) {
                        break;
                    }
                case DRAGON_SEEKER:
                case 0x120e:
                case INVITATION_TO_A_DARK_SLEEP:
                case HANNIBAL_NECROMANCER:
                case BERFOMET:
                case 0x12b4:
                case 0x1334:
                case 0x1341:
                case VISER_DES:
                case MARAUDING_CAPTAIN:
                case 0x14cc:
                case 0x14fd:
                case 0x1503:
                case 0x1526:
                case 0x158e:
                case 0x15b6:
                case 0x15d0:
                case 0x15d4:
                case BREAKER_THE_MAGICAL_WARRIOR:
                case 0x164a:
                case TSUKUYOMI:
                case DARK_MAGICIAN_OF_CHAOS:
                case 0x16fd:
                case MANJU_OF_THE_TEN_THOUSAND_HANDS:
                case OJAMA_KING:
                case GREEN_GADGET:
                case RED_GADGET:
                case YELLOW_GADGET:
                case 0x189e:
                case 0x1900:
                case 0x1938:
                case WHITE_HORNS_D:
                case 0x19c0:
                case 0x19c6:
                case 0x19d3:
                case ELEMENTAL_HERO_AIRMAN:
                case CYBERDARK_HORN:
                case CYBERDARK_EDGE:
                case CYBERDARK_KEEL:
                case 0x1b1a:
                    Ov002_TryTriggerEffect(((summon->player << 31) & 0x80000000) |
                                                   TRIGGER_BITS(EVENT_NORMAL_SUMMON) |
                                                   (((u32)summon->slot << 16) & 0x1f0000) |
                                                   (u16)summon->card,
                            (u16)event.copy, *(u32 *)&event);
                    break;
                }
            }
            player = summon->player;
            slotIndex = summon->slot;
            faceUp = SLOT(player, slotIndex).faceUp;
            slotFlags = SLOT(player, slotIndex).flags;
            if (EFFECT_ACTIVE(faceUp, slotFlags)) {
                switch (summon->card) {
                case 0x1837:
                case 0x1913:
                case 0x1962:
                    Ov002_QueueCardActivation(player, slotIndex, summon->copy);
                    Ov002_QueueChangeUncappedCounters(summon->player, summon->slot, 3);
                    break;
                case 0x19bf:
                    Ov002_QueueCardActivation(player, slotIndex, summon->copy);
                    Ov002_QueueChangeUncappedCounters(summon->player, summon->slot, 2);
                    break;
                }
            }
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    }
    return 1;
}
