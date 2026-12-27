#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum { COLD_WAVE = 0x1407 };

extern unsigned int Card_GetType(int id);
extern int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int func_02031538(int);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_IsSlotProhibited(int, int);
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *self, Ov002Effect *other);
extern int Ov002_CanUseFaceUpSlotById(int side, int slot, u16 id);
extern int Ov002_CanPlaySetSlotById(int side, int slot, u16 id);
extern int Ov002_HasPlayerStartedEffect(u16 id);

int Ov002_GetSpellTrapActionMask(u16 card, int player, int slot) {
    Ov002Slot *entry = &SLOT(player, slot);
    int actions = 0;
    if (Ov002_IsSlotProhibited(player, slot)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.unk1d80 = 0x10;
        }
        return 0;
    }
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        if (Card_IsMonster(card) == 0 && entry->faceUp && func_02031538(card)) {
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
    if (entry->faceUp == 0) {
        switch (Card_GetType(card)) {
        case CARD_TYPE_SPELL: {
            int canActivateNow = 0;
            int phase;
            DUEL.unk1d80 = 4;
            if (Card_GetIcon(card) == 5) {
                canActivateNow = 1;
            }
            phase = DUEL.phase;
            if (phase == MAIN_PHASE_1 || phase == MAIN_PHASE_2) {
                if (DUEL.turnPlayer == DUEL_INFO.localPlayer) {
                    canActivateNow = 1;
                }
            }
            if (phase == STANDBY_PHASE && card == CURSE_OF_FIEND) {
                canActivateNow = 1;
            }
            if (canActivateNow) {
                if (Card_GetIcon(card) == 3) {
                    DUEL.unk1d80 = 10;
                }
                if (Ov002_CanPlaySetSlotById(player, slot, card)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
            } else if (phase == BATTLE_PHASE) {
                DUEL.unk1d80 = 5;
            }
            break;
        }
        case CARD_TYPE_TRAP:
            DUEL.unk1d80 = 4;
            if (Ov002_CanPlaySetSlotById(player, slot, card)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
            break;
        }
    } else {
        if (Ov002_HasPlayerStartedEffect(card)) {
            DUEL.unk1d80 = 4;
            if (Ov002_CanUseFaceUpSlotById(player, slot, card)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
    }
    if (Card_IsMonster(card) == 0) {
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE)) {
            actions &= ~(1 << ACTION_ACTIVATE);
        }
    }
    return actions;
}
