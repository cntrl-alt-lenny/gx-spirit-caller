#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum { SET_BACK_ROW_MASK = 0x80 };
enum { COLD_WAVE = 0x1407 };
enum { ICON_QUICK_PLAY = 5 };

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_HasHandActivation(int x);
extern int Card_IsBackRowSettableMonster(int x);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_IsSpellTrapSetBlocked(int cardId);
extern int Ov002_HasSpellZoneForCard(int player, int cardId);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_PassesCardBanAndLifePointChecks(int player, int cardId);
extern int Ov002_CanSetSpellOrTrap(int player);
extern int Ov002_CanPlayHandCardById(int side, int slot, int id);
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
extern int Ov002_GetSpecialSummonMask(int player, int copy);

/* The actions, one bit each, that the local player has for a hand card in the current phase. Where
 * something is not possible, DUEL.actionBlockReason mostly gets a number for the reason. */
int Ov002_GetHandActionMask(int id, int player, int handIndex) {
    Ov002CardWord *entry = &DUEL.players[player & 1].hand[handIndex];
    int actions;
    int copy = COPY_AT(entry);

    actions = 0;
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        return 0;
    }
    if (Ov002_IsCardProhibited(id, -1)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 16;
        }
        return 0;
    }
    if (!Ov002_PassesCardBanAndLifePointChecks(player, id)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 23;
        }
        return 0;
    }
    switch (DUEL.phase) {
    case MAIN_PHASE_1:
    case MAIN_PHASE_2: {
        int type = Card_GetType(id);

        switch (type) {
        case CARD_TYPE_SPELL:
        case CARD_TYPE_TRAP:
            if (Ov002_HasSpellZoneForCard(player, id)) {
                if (Ov002_CanPlayHandCardById(player, handIndex, id)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
                if (Ov002_CanSetSpellOrTrap(player)) {
                    if (!Ov002_IsSpellTrapSetBlocked(id)) {
                        actions |= SET_BACK_ROW_MASK;
                    }
                }
            } else {
                DUEL.actionBlockReason = 12;
            }
            break;
        default:
            if (Card_IsSpecialSummonOnly(id)) {
                DUEL.actionBlockReason = 13;
                actions |= Ov002_GetSpecialSummonMask(player, copy);
            } else if (!((SLOT(player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1)) {
                actions |= Ov002_GetNormalSummonOrSetMask(player, copy);
                actions |= Ov002_GetSpecialSummonMask(player, copy);
            } else {
                DUEL.actionBlockReason = 2;
                actions |= Ov002_GetSpecialSummonMask(player, copy);
            }
            if (Card_IsBackRowSettableMonster(id) && Ov002_HasSpellZoneForCard(player, id) &&
                    Ov002_CanSetSpellOrTrap(player)) {
                actions |= SET_BACK_ROW_MASK;
            }
            if (Card_HasHandActivation(id)) {
                if (Ov002_CanPlayHandCardById(player, handIndex, id)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
            }
        }
        break;
    }
    case BATTLE_PHASE:
        switch (Card_GetType(id)) {
        case CARD_TYPE_SPELL:
            if (Card_GetIcon(id) != ICON_QUICK_PLAY) {
                DUEL.actionBlockReason = 5;
            } else if (Ov002_HasSpellZoneForCard(player, id)) {
                if (Ov002_CanPlayHandCardById(player, handIndex, id)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
            } else {
                DUEL.actionBlockReason = 12;
            }
            break;
        case CARD_TYPE_TRAP:
            DUEL.actionBlockReason = 15;
            if (Ov002_CanPlayHandCardById(player, handIndex, id)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
            break;
        default:
            DUEL.actionBlockReason = 6;
            break;
        }
        break;
    }
    if (!Card_IsMonster(id)) {
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE)) {
            actions &= ~(SET_BACK_ROW_MASK | (1 << ACTION_ACTIVATE));
        }
    }
    return actions;
}
