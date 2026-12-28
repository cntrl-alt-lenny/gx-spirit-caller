#include "../game/ov002_summon.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Card_IsToken(int id);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern void Ov002_RequestTyrantDragonTribute(int player, u16 excludedLocation, int type, int count);
extern int Ov002_AiChooseSummonPosition(int player, int cardId, int faceUp, int tributeCount,
        u16 *tributes, int specialSummon);

static inline u32 PackPlacement(
        u32 player, u32 slot, u32 hasExtra, u32 faceUp, u32 battlePosition) {
    return (player & 1) | ((slot & 31) << 1) | (hasExtra << 6) | ((faceUp & 1) << 14) |
           ((battlePosition & 1) << 15);
}
int Ov002_RunSpecialSummonPlacement(void) {
    Ov002Selection *summon = &SUMMON;
    u16 extra;
    int triggerMonster;
    Ov002SummonEvent event;
    u32 trigger;

    switch (summon->phase) {
    case 0:
        if (summon->position == ASK_POSITION) {
            if (Ov002_LacksPlayerEffect1A1B(summon->player) == 0) {
                summon->position = SUMMON_ATTACK;
            } else {
                if (PLAYER_TYPE[summon->player] == COMPUTER_PLAYER) {
                    DUEL.dialogResult = Ov002_AiChooseSummonPosition(summon->player, summon->card,
                            summon->faceUp, summon->count, summon->list, 1);
                } else {
                    if ((summon->copy >> 1) == 0) {
                        summon->copy =
                                summon->player + (DUEL.players[summon->player & 1].nextIndex << 1);
                        DUEL.records[summon->copy].id = (u16)summon->card;
                    }
                    Ov002_AskForCardPosition(0xf7, summon->copy, summon->faceUp);
                }
            }
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (summon->position == ASK_POSITION) {
            summon->position = DUEL.dialogResult;
            if (!summon->position) {
                summon->faceUp = 1;
            }
        }
        if (summon->faceUp) {
            u32 command = (((SUMMON.flags & OPPOSING_SIDE) > 0) ^ summon->player)
                                  ? DUEL_CMD_PLAYER_BIT
                                  : 0;
            command |= DUEL_CMD_SEND_SUMMON_NOTICE;
            Ov002_QueueCommand((u16)command, (u16)summon->card, (u16)summon->position,
                    (u16)((summon->flags & SUMMON_FLAG_0 ? 1 : 0) + 5));
        }
        switch (summon->card) {
        case TYRANT_DRAGON:
            if (SUMMON.flags & FROM_GRAVE) {
                Ov002_RequestTyrantDragonTribute(summon->player, 0xffff, 1, 1);
            }
            break;
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2:
        if (Card_IsToken(summon->card)) {
            Ov002_QueueCommand(
                    (u16)((summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CREATE_MONSTER),
                    (u16)((u8)(summon->faceUp | (summon->position << 1) | (summon->slot << 4))
                            << 8),
                    (u16)summon->card, 0);
        } else {
            extra = 0;
            if (summon->card == LAVA_GOLEM) {
                Ov002_AddPlayerEffect(summon->player, (u16)summon->card, 1, 0);
            }
            if (summon->flags & SUMMON_FLAG_0) {
                switch (summon->card) {
                case EMBODIMENT_OF_APOPHIS:
                case METAL_REFLECT_SLIME:
                case 0x172f:
                case STRONGHOLD_THE_MOVING_FORTRESS:
                case 0x1aca:
                    extra = (u16)Ov002_FindCard(summon->copy);
                    break;
                case UFOROID_FIGHTER: {
                    int value = EFFECTS.summonValue6a8;
                    if (value > 0xffff) {
                        value = 0xffff;
                    }
                    extra = (u16)value;
                } break;
                case CHIMERATECH_OVERDRAGON:
                    extra = (u16)EFFECTS.summonValue6a4;
                    break;
                }
            }
            {
                Ov002_QueueCommand(DUEL_CMD_MOVE_COPY_AND_SET_SUMMON_FLAGS,
                        PackPlacement(summon->player, summon->slot,
                                (summon->flags & SUMMON_FLAG_0) > 0, summon->faceUp,
                                summon->position),
                        (u16)summon->copy, extra);
            }
        }
        summon = &SUMMON;
        summon->phase = 8;
        return 0;
    case 8: {
        if (!SLOT(summon->player, summon->slot).card.id) {
            return 1;
        }
        Ov002_QueueCommand(
                (u16)((summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_SUMMON_FLAGS),
                (u16)summon->slot, SUMMON.flags, summon->count);
    }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 9:
        if (Ov002_UpdateDisabledSlotEffects()) {
            return 0;
        }
        /* The summoning card determines which lasting effect to attach. */
        switch ((int)summon->savedCard) {
        case MONSTER_REBORN:
        case 0x17d5:
        case 0x1a2b:
        case 0x1a2c:
        case 0x1a2d:
        case 0x1a2e:
            Ov002_QueueAddSlotEffect(summon->player, summon->slot, summon->savedCard, 5, 0);
            break;
        case ROPE_OF_LIFE:
        case SILENT_FIEND:
        case 0x188f:
        case 0x196b:
        case 0x196c:
        case 0x196d:
        case 0x196e:
        case THE_GRAVE_OF_ENKINDLING:
        case VEHICROID_CONNECTION_ZONE:
            Ov002_QueueAddSlotEffect(summon->player, summon->slot, summon->savedCard, 3, 0);
            break;
        case HELIOS_DUO_MEGISTUS:
        case HELIOS_TRIS_MEGISTUS:
            if (SUMMON.flags & FROM_GRAVE) {
                Ov002_QueueAddSlotEffect(summon->player, summon->slot, summon->savedCard, 3, 0);
            }
            break;
        case LAST_TURN:
            Ov002_QueueAddSlotEffect(summon->player, summon->slot, summon->savedCard, 1, 1);
            break;
        case SUMMONER_OF_ILLUSIONS:
        case 0x156a:
        case TRIBUTE_DOLL:
        case MAGICAL_SCIENTIST:
        case ARCHFIEND_S_ROAR:
        case RETURN_FROM_THE_DIFFERENT_DIMENSION:
        case 0x1876:
        case 0x1900:
        case LEVEL_MODULATION:
        case FAKE_HERO:
        case RITUAL_FOREGONE:
        case INSTANT_FUSION:
        case OVER_DESTINY:
            Ov002_QueueAddSlotEffect(summon->player, summon->slot, summon->savedCard, 2, 0);
            break;
        case 0x17d1:
        case 0x1822:
        case 0x185e:
        case 0x1ad6:
        case 0x1ad7:
        case 0x1adc:
        case 0x1add:
            Ov002_QueueAddSlotEffect(summon->player, summon->slot, (u16)summon->card, 3, 0);
            break;
        case 0x1595:
            Ov002_QueueSetSlotCounter(summon->player, summon->slot, 1 - summon->player);
            break;
        case 0x19d2:
            Ov002_QueueSetSlotCounter(summon->player, summon->slot, 1);
            break;
        case POWER_BOND:
            Ov002_QueueAddSlotEffect(summon->player, summon->slot, summon->savedCard, 3, 0);
            Ov002_AddPlayerEffect(summon->player, summon->savedCard, 1,
                    (u16)Ov002_GetSlotBaseAttack(summon->player, summon->slot));
            break;
        case CELESTIAL_TRANSFORMATION: {
            int value = Ov002_GetSlotAttack(summon->player, summon->slot) / 2;
            if (value > 0xffff) {
                value = 0xffff;
            }
            Ov002_QueueAddSlotEffect(
                    summon->player, summon->slot, summon->savedCard, 2, (u16)value);
        } break;
        case 0x1a65:
            Ov002_QueueAddSlotEffect(summon->player, summon->slot, summon->savedCard,
                    (u16)((u8)((DUEL.turnPlayer != summon->player) + 1) << 4 | 2), 0);
            break;
        }
        if (Ov002_IsSlotFaceUpWithoutFlags1Or2(summon->player, summon->slot)) {
            triggerMonster = 0;
            switch (summon->card) {
            case THE_LAST_WARRIOR_FROM_ANOTHER_PLANET:
            case THE_WINGED_DRAGON_OF_RA:
            case GRADIUS_OPTION:
            case 0x164a:
            case 0x167c:
            case DARK_MAGICIAN_OF_CHAOS:
            case 0x16fb:
            case 0x1745:
            case SPIRIT_OF_THE_PHARAOH:
            case 0x17c9:
            case OJAMA_KING:
            case GREEN_GADGET:
            case RED_GADGET:
            case YELLOW_GADGET:
            case WHITE_HORNS_D:
            case 0x19a7:
            case 0x19f4:
            case ELEMENTAL_HERO_AIRMAN:
            case CYBERDARK_DRAGON:
                triggerMonster = 1;
                break;
            case 0x16f7:
                if (SUMMON.flags & FROM_GRAVE) {
                    triggerMonster = 1;
                }
                break;
            case 0x176c:
            case SACRED_PHOENIX_OF_NEPHTHYS:
            case 0x197d:
            case 0x1a28:
            case 0x1a92:
                triggerMonster = (summon->savedCard == summon->card);
                break;
            case 0x190a:
                triggerMonster =
                        (summon->savedCard == summon->card && !(SUMMON.flags & FROM_GRAVE));
                break;
            case ELEMENTAL_HERO_ERIKSHIELER:
            case CHIMERATECH_OVERDRAGON:
                triggerMonster = (SUMMON.flags & SUMMON_FLAG_0) != 0;
                break;
            case DESTINY_HERO_DREADMASTER:
                if (summon->savedCard == CLOCK_TOWER_PRISON) {
                    triggerMonster = 1;
                }
                break;
            }
            if (triggerMonster) {
                event.player = summon->player;
                event.slot = summon->slot;
                event.faceUp = 1;
                event.position = summon->position;
                event.copy = SLOT(summon->player, summon->slot).card.player +
                             SLOT(summon->player, summon->slot).card.index * 2;
                event.opposingSide = 0;
                event.flag17 = (SUMMON.flags & SUMMON_FLAG_0) > 0;
                event.distinct = summon->distinct;
                trigger = ((summon->player << 31) & 0x80000000) |
                          TRIGGER_BITS(EVENT_SPECIAL_SUMMON) | ((summon->slot << 16) & 0x1f0000) |
                          (u16)summon->card;
                Ov002_TryTriggerEffect(trigger, (u16)event.copy, *(int *)&event);
            }
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    default:
        return 1;
    }
}
