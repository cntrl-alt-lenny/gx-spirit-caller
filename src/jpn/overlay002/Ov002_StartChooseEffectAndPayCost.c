#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char data_ov002_022cf098[], data_ov002_022cf09c[];
#define DECK_COUNT(p) (*(u32 *)(data_ov002_022cf09c + PLAYER_OFFSET(p)))

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_CanActivateUnionEquipOrSummon(void *effect, int context);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_TargetsOneMonsterSlot(Ov002Effect *);
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CanSpecialSummon(int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountFittingSlotsOf(int effect, int player);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);
extern int Ov002_StartPayLifePoints(void *effect, int);
extern int Ov002_StartMarkOncePerTurn(void *effect, int);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern void func_ov002_021dea38(int, int);
extern void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartChooseEffectAndPayCost(Ov002Effect *effect, Ov002Effect *previous) {
    int message = MSG_CHOOSE_EFFECT;
    int flags = 0;

    switch (EFFECTS.startState) {
    case 0:
        switch (effect->id) {
        case CYBER_RAIDER:
            effect->targets[2] = 2;
            flags = 1;
            if (Ov002_CountFittingSlots(effect)) {
                flags |= 2;
            }
            break;
        case DRAGONS_GUNFIRE:
            flags = 1;
            if (Ov002_CountFittingSlots(effect)) {
                flags |= 2;
            }
            break;
        case ENEMY_CONTROLLER:
            effect->targets[2] = 2;
            flags = 1;
            if (Ov002_CountFittingSlots(effect)) {
                if (Ov002_CountTributableMonstersExcept(effect->player, -1)) {
                    flags |= 2;
                }
            }
            break;
        case CARD_SHUFFLE:
            if (DECK_COUNT(effect->player)) {
                flags |= 1;
            }
            if (DECK_COUNT(1 - effect->player)) {
                flags |= 2;
            }
            message = MSG_CHOOSE_DECK;
            break;
        case 0x15cf:
            if (Ov002_CanActivateUnionEquipOrSummon(effect, (int)previous)) {
                flags |= 1;
            }
            if (TURN.phase == MAIN_PHASE_1) {
                if (Ov002_CountActiveCards(MASK_OF_RESTRICT) == 0) {
                    flags |= 2;
                }
            }
            break;
        case 0x15d3:
        case 0x1916:
            if (Ov002_CanActivateUnionEquipOrSummon(effect, (int)previous)) {
                flags |= 1;
            }
            if (Ov002_SlotHasEffect(effect->player, effect->slot, 0x15d3) == 0) {
                flags |= 2;
            }
            break;
        case POISON_OF_THE_OLD_MAN:
        case PENALTY_GAME:
            flags = 3;
            break;
        case SPELL_SHIELD_TYPE_8:
            if (Ov002_TargetsOneMonsterSlot(previous)) {
                flags |= 1;
            }
            if (Ov002_HasSendableHandCost(effect->player, 1, effect->copy, 0, 1)) {
                flags |= 2;
            }
            break;
        case FORMATION_UNION:
            effect->targets[2] = 1;
            if (Ov002_FindFreeSpellZone(effect->player) >= 0) {
                if (Ov002_CountFittingSlots(effect)) {
                    flags |= 1;
                }
            }
            effect->targets[2] = 2;
            if (Ov002_CanSpecialSummon(effect->player)) {
                if (Ov002_CountFreeMonsterZones(effect->player)) {
                    if (Ov002_CountFittingSlots(effect)) {
                        flags |= 2;
                    }
                }
            }
            break;
        case JUDGMENT_OF_PHARAOH:
            if (Ov002_CountInGrave(effect->player, YU_JO_FRIENDSHIP)) {
                flags |= 1;
            }
            if (Ov002_CountInGrave(effect->player, UNITY)) {
                flags |= 2;
            }
            break;
        case CORPSE_OF_YATA_GARASU:
            flags = 1;
            if (Ov002_CountFittingSlots(effect)) {
                if (DECK_COUNT(effect->player) >= 2) {
                    flags |= 2;
                }
            }
            break;
        case NECKLACE_OF_COMMAND: {
            int player = effect->player;
            if (DECK_COUNT(player)) {
                if (TURN.phase == DRAW_PHASE || Ov002_CountActiveCardsOf(1 - player,
                        PROTECTOR_OF_THE_SANCTUARY,
                        -1) == 0) {
                    flags |= 1;
                }
            }
            if (*(u32 *)(data_ov002_022cf098 + ((1 - effect->player) & 1) * 0x868)) {
                flags |= 2;
            }
            break;
        }
        }
        if (flags == 0) {
            return -1;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            switch (effect->id) {
            case CYBER_RAIDER:
                if (Ov002_CountFittingSlotsOf((int)effect, 1 - effect->player)) {
                    TURN.dialogResult = 1;
                } else {
                    TURN.dialogResult = 0;
                }
                break;
            case DRAGONS_GUNFIRE:
                if ((flags & 2) && Ov002_CountFittingSlotsOf((int)effect, 1 - effect->player)) {
                    TURN.dialogResult = 1;
                } else {
                    TURN.dialogResult = 0;
                }
                break;
            case CARD_SHUFFLE:
            case JUDGMENT_OF_PHARAOH:
            case CORPSE_OF_YATA_GARASU:
                if (flags & 2) {
                    TURN.dialogResult = 1;
                } else {
                    TURN.dialogResult = 0;
                }
                break;
            default:
                if (flags & 1) {
                    TURN.dialogResult = 0;
                } else {
                    TURN.dialogResult = 1;
                }
                break;
            }
        } else {
            int first = Ov002_GetEffectOptionMessage(effect->id, 0);
            int second = Ov002_GetEffectOptionMessage(effect->id, 1);
            Ov002_AskFromFourOptions(message, first, second, 0, 0, flags);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        effect->targets[2] = TURN.dialogResult + 1;
        Ov002_RequestShowSelection(1 - effect->player, effect->id, TURN.dialogResult);
        EFFECTS.startState++;
        return flags;
    case 2:
        switch (effect->id) {
        case ENEMY_CONTROLLER:
            if (effect->targets[2] == 2) {
                Ov002_RequestTributeChoice(effect->player, 0xffff, 1);
            }
            break;
        case CARD_SHUFFLE:
            Ov002_StartPayLifePoints(effect, (int)previous);
            Ov002_StartMarkOncePerTurn(effect, (int)previous);
            break;
        case 0x15cf:
            if (effect->targets[2] == 1) {
                Ov002_StartMarkOncePerTurn(effect, (int)previous);
            }
            if (effect->targets[2] == 2) {
                int key = Ov002_GetEquippedSlot(effect->player, effect->slot);
                Ov002Slot *entry;
                func_ov002_021dea38(effect->player, effect->slot);
                entry = &DUEL.players[(unsigned char)key &
                        1].slots[(short)(unsigned char)((u16)key >> 8)];
                effect->targets[3] = COPY(entry->card);
            }
            break;
        case 0x15d3:
        case 0x1916:
            if (effect->targets[2] == 1) {
                Ov002_StartMarkOncePerTurn(effect, (int)previous);
            }
            if (effect->targets[2] == 2) {
                Ov002_QueueAddSlotEffect(effect->player, effect->slot, 0x15d3, 2, 0);
            }
            break;
        case SPELL_SHIELD_TYPE_8:
            if (effect->targets[2] == 2) {
                Ov002_RequestSendHandAsCost(effect->player, 1, 0, 1);
            }
            break;
        case JUDGMENT_OF_PHARAOH:
            Ov002_StartPayLifePoints(effect, (int)previous);
            break;
        }
        return 1;
    }
    return flags;
}
