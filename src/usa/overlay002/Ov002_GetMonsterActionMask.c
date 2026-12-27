#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum { ATTACK_MASK = 1, FLIP_SUMMON_MASK = 0x20, POSITION_8_MASK = 0x100, POSITION_9_MASK = 0x200 };

extern int Card_IsMonster(int id);
extern int func_02031538(int);
extern int Ov002_IsSlotProhibited(int, int);
extern int Ov002_CanChangeBattlePosition(int, int);
extern int Ov002_CanFlipSummon(int, int);
extern int func_ov002_021bdd00(int, int);
extern int func_ov002_021be1f8(int, int, int);
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *self, Ov002Effect *other);
extern int Ov002_HasPlayerStartedEffect(u16 id);

int Ov002_GetMonsterActionMask(u16 card, int player, int slot) {
    Ov002Slot *entry = &SLOT(player, slot);
    int actions = 0;
    if (slot > LAST_MONSTER_SLOT) {
        return actions;
    }
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        if (Card_IsMonster(card) && entry->faceUp && func_02031538(card)) {
            Ov002Effect effect = {0};
            effect.id = card;
            effect.player = (u16)player;
            effect.swapPlayer = 1;
            effect.slot = (u16)slot;
            effect.event = 0;
            effect.category = 3;
            effect.copy = (u16)COPY(SLOT(player, slot).card);
            DUEL.unk1d80 = 4;
            if (Ov002_CanUseFaceUpEffect(&effect, 0)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
        return actions;
    }
    switch (DUEL.phase) {
    case MAIN_PHASE_1:
    case MAIN_PHASE_2:
        if (Ov002_IsSlotProhibited(player, slot)) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.unk1d80 = 0x10;
            }
        } else if (Ov002_CanChangeBattlePosition(player, slot)) {
            if (entry->faceUp) {
                if (entry->battlePosition) {
                    actions |= POSITION_8_MASK;
                } else {
                    actions |= POSITION_9_MASK;
                }
            } else {
                if (!entry->battlePosition) {
                    actions |= POSITION_9_MASK;
                }
                if (Ov002_CanFlipSummon(player, slot)) {
                    actions |= FLIP_SUMMON_MASK;
                }
            }
        }
        break;
    case BATTLE_PHASE:
        if (!func_ov002_021bdd00(player, slot)) {
            DUEL.unk1d80 = 7;
            if (func_ov002_021be1f8(player, slot, 1)) {
                actions |= ATTACK_MASK;
            }
        } else {
            DUEL.unk1d80 = 8;
        }
        break;
    }
    if (SLOT(player, slot).faceUp && Card_IsMonster(card) && Ov002_HasPlayerStartedEffect(card)) {
        Ov002Effect effect = {0};
        effect.id = card;
        effect.player = (u16)player;
        effect.slot = (u16)slot;
        effect.event = 0;
        effect.category = 3;
        effect.copy = (u16)COPY(SLOT(player, slot).card);
        DUEL.unk1d80 = 4;
        if (Ov002_CanUseFaceUpEffect(&effect, 0)) {
            actions |= 1 << ACTION_ACTIVATE;
        }
    }
    return actions;
}
