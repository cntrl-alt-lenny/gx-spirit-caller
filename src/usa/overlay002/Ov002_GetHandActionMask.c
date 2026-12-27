#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum { SET_BACK_ROW_MASK = 0x80 };
enum { COLD_WAVE = 0x1407 };

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0203141c(int);
extern int func_0203176c(int);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_IsSpellTrapSetBlocked(int);
extern int Ov002_HasSpellZoneForCard(int player, int);
extern int Ov002_IsCardProhibited(int, int);
extern int func_ov002_021c9b08(int, int);
extern int func_ov002_021c9b68(int);
extern int Ov002_CanPlayHandCardById(int side, int slot, int id);
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
extern int Ov002_GetSpecialSummonMask(int player, int copy);

int Ov002_GetHandActionMask(int card, int player, int handIndex) {
    Ov002CardWord *entry = &DUEL.players[player & 1].hand[handIndex];
    int actions;
    int copy = COPY_AT(entry);
    actions = 0;
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        return 0;
    }
    if (Ov002_IsCardProhibited(card, -1)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.unk1d80 = 0x10;
        }
        return 0;
    }
    if (!func_ov002_021c9b08(player, card)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.unk1d80 = 0x17;
        }
        return 0;
    }
    switch (DUEL.phase) {
    case MAIN_PHASE_1:
    case MAIN_PHASE_2: {
        int type = Card_GetType(card);
        switch (type) {
        case CARD_TYPE_SPELL:
        case CARD_TYPE_TRAP:
            if (Ov002_HasSpellZoneForCard(player, card)) {
                if (Ov002_CanPlayHandCardById(player, handIndex, card)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
                if (func_ov002_021c9b68(player)) {
                    if (!Ov002_IsSpellTrapSetBlocked(card)) {
                        actions |= SET_BACK_ROW_MASK;
                    }
                }
            } else {
                DUEL.unk1d80 = 0xc;
            }
            break;
        default:
            if (Card_IsSpecialSummonOnly(card)) {
                DUEL.unk1d80 = 0xd;
                actions |= Ov002_GetSpecialSummonMask(player, copy);
            } else if (!((SLOT(player, PLAYER_EFFECTS).flags >> 17) & 1)) {
                actions |= Ov002_GetNormalSummonOrSetMask(player, copy);
                actions |= Ov002_GetSpecialSummonMask(player, copy);
            } else {
                DUEL.unk1d80 = 2;
                actions |= Ov002_GetSpecialSummonMask(player, copy);
            }
            if (func_0203176c(card) && Ov002_HasSpellZoneForCard(player, card) &&
                    func_ov002_021c9b68(player)) {
                actions |= SET_BACK_ROW_MASK;
            }
            if (func_0203141c(card)) {
                if (Ov002_CanPlayHandCardById(player, handIndex, card)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
            }
        }
    } break;
    case BATTLE_PHASE:
        switch (Card_GetType(card)) {
        case CARD_TYPE_SPELL:
            if (Card_GetIcon(card) != 5) {
                DUEL.unk1d80 = 5;
            } else if (Ov002_HasSpellZoneForCard(player, card)) {
                if (Ov002_CanPlayHandCardById(player, handIndex, card)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
            } else {
                DUEL.unk1d80 = 0xc;
            }
            break;
        case CARD_TYPE_TRAP:
            DUEL.unk1d80 = 0xf;
            if (Ov002_CanPlayHandCardById(player, handIndex, card)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
            break;
        default:
            DUEL.unk1d80 = 6;
            break;
        }
        break;
    }
    if (!Card_IsMonster(card)) {
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE)) {
            actions &= ~(SET_BACK_ROW_MASK | (1 << ACTION_ACTIVATE));
        }
    }
    return actions;
}
