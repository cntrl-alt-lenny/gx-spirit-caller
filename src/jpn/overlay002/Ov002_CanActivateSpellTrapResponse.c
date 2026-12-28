#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_IsResponseTargetFor12DA(int x);
extern int IsValue12D3Or147E(int card);
extern int Ov002_GetSpellTrapThreatClass(Ov002Effect *effect);
extern int Ov002_TargetsOneMonsterSlot(Ov002Effect *);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountSpellCountersOf(int player);
extern int Ov002_GetSpellCounterCost(Ov002Effect *effect);
extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, Ov002Effect *unusedContext);
extern char gOv002_HandCounts[];

/* The previous link must come from the Spell/Trap table on the field. */
int Ov002_CanActivateSpellTrapResponse(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->slot > FIELD_SLOT) {
        return 0;
    }
    if (previous->category != 0) {
        return 0;
    }
    if (IsValue12D3Or147E(previous->id) != 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x12f5:
        if (previous->player == effect->player) {
            return 0;
        }
        return previous->id == DARK_HOLE;
    case 0x12f6:
        if (previous->player == effect->player) {
            return 0;
        }
        return previous->id == MONSTER_REBORN;
    case 0x12f7:
        if (previous->player == effect->player) {
            return 0;
        }
        return previous->id == RAIGEKI;
    case 0x131c:
        if (previous->player == effect->player) {
            return 0;
        }
        return (previous->id == HARPIES_FEATHER_DUSTER) * 2;
    case MAGIC_JAMMER:
    case DARK_PALADIN:
    case SPELL_VANISHING:
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        return Ov002_CanActivateWithDiscardCost(effect, previous);
    case SEVEN_TOOLS_OF_THE_BANDIT:
        return Card_GetType(previous->id) == CARD_TYPE_TRAP;
    case TRAP_JAMMER:
        if (previous->player == effect->player) {
            return 0;
        }
        if (TURN.phase != 3) {
            return 0;
        }
        return Card_GetType(previous->id) == CARD_TYPE_TRAP;
    case MAGIC_DRAIN:
        if (previous->player == effect->player) {
            return 0;
        }
        return Card_GetType(previous->id) == CARD_TYPE_SPELL;
    case JUDGMENT_OF_ANUBIS:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        if (Ov002_CanActivateWithDiscardCost(effect, previous) == 0) {
            return 0;
        }
        switch (Ov002_GetSpellTrapThreatClass(previous)) {
        case 1:
        case 4:
            return 1;
        default:
            return 0;
        }
    case RIRYOKU_FIELD:
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        return Ov002_TargetsOneMonsterSlot(previous) != 0;
    case TUTAN_MASK:
        if (previous->targetCount == 1) {
            if (Card_IsMonster(previous->id) == 0) {
                int target = (int)Ov002_GetTargetSlot(previous, 0);
                int slot = (u8)((u16)target >> 8);
                int player = (u8)target;
                if (slot <= LAST_MONSTER_SLOT) {
                    if (ACTIVE(PLAYER_OFFSET(player), slot) != 0) {
                        if (Ov002_GetSlotType(player, slot) == 2) {
                            return 1;
                        }
                    }
                }
            }
        }
        return 0;
    case CURSE_OF_ROYAL:
        if (Card_IsMonster(previous->id) == 0) {
            if (Ov002_GetSpellTrapThreatClass(previous) != 0) {
                if (Ov002_GetSpellTrapThreatClass(previous) < 4) {
                    return 1;
                }
            }
        }
        return 0;
    case SPELL_SHIELD_TYPE_8:
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        if (Ov002_TargetsOneMonsterSlot(previous) != 0) {
            return 1;
        }
        return Ov002_HasSendableHandCost(effect->player, 1, effect->copy, 0, 1) != 0;
    case JAR_ROBBER:
        return previous->id == POT_OF_GREED;
    case ANTI_SPELL:
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        {
            int counters = Ov002_CountSpellCountersOf(effect->player);
            return counters >= Ov002_GetSpellCounterCost(effect);
        }
    case CURSED_SEAL_OF_THE_FORBIDDEN_SPELL:
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        return Ov002_HasDiscardCostCards(effect->player, 1, effect->copy, 0, 1) != 0;
    case ARMOR_BREAK:
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        return Card_GetIcon(previous->id) == 3;
    case SPELL_STOPPING_STATUTE:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        return Card_GetIcon(previous->id) == 4;
    case ROYAL_SURRENDER:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != CARD_TYPE_TRAP) {
            return 0;
        }
        return Card_GetIcon(previous->id) == 4;
    case FEATHER_WIND:
        return Ov002_CountFaceUpCardsOf(effect->player, ELEMENTAL_HERO_AVIAN) > 0;
    case 0x148c: {
        int side = effect->player ^ effect->swapPlayer;
        if (TURN.turnPlayer == 1 - side) {
            int otherSide = previous->player ^ previous->swapPlayer;
            if (otherSide != side) {
                if (Card_GetType(previous->id) == CARD_TYPE_SPELL) {
                    return Ov002_CanTribute(effect->player ^ effect->swapPlayer, effect->player,
                            effect->slot);
                }
            }
        }
    }
        return 0;
    case 0x14b6:
        if (Card_GetType(previous->id) == CARD_TYPE_SPELL) {
            if (Card_GetIcon(previous->id) == 0) {
                return 1;
            }
        }
        return 0;
    case 0x14c7:
        if (Card_GetType(previous->id) == CARD_TYPE_TRAP) {
            if (Card_GetIcon(previous->id) == 0) {
                return 1;
            }
        }
        return 0;
    case 0x17c6:
    case MALFUNCTION:
        return Card_GetType(previous->id) == CARD_TYPE_TRAP;
    case HORUS_THE_BLACK_FLAME_DRAGON_LV8:
    case GOBLIN_OUT_OF_THE_FRYING_PAN:
        return Card_GetType(previous->id) == CARD_TYPE_SPELL;
    case 0x183a:
        if ((previous->player ^ previous->swapPlayer) != (effect->player ^ effect->swapPlayer)) {
            if (Card_GetType(previous->id) == CARD_TYPE_TRAP) {
                return Ov002_CanTribute(effect->player ^ effect->swapPlayer, effect->player,
                        effect->slot);
            }
        }
        return 0;
    case 0x1a24:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != CARD_TYPE_TRAP) {
            return 0;
        }
        return Ov002_CanActivateWithListableOtherHandCard(effect, previous);
    case 0x1a25:
        if (previous->player == effect->player) {
            return 0;
        }
        if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
            return 0;
        }
        return Ov002_CanActivateWithListableOtherHandCard(effect, previous);
    case 0x12da:
        if (Card_IsResponseTargetFor12DA(previous->id) == 0) {
            return 0;
        }
        switch (previous->id) {
        case THE_CHEERFUL_COFFIN:
            if (*(int *)(gOv002_HandCounts + ((1 - effect->player) & 1) * 0x868) == 0) {
                return 0;
            }
            break;
        case THE_INEXPERIENCED_SPY:
        case CONFISCATION:
        case DELINQUENT_DUO:
        case THE_FORCEFUL_SENTRY:
            if (Ov002_CountHandExceptSource(effect, effect->player) == 0) {
                return 0;
            }
            break;
        }
        return 1;
    default:
        return 0;
    }
}
