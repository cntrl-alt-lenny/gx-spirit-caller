#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum { COLD_WAVE = 0x1407 };
enum { ICON_EQUIP = 3, ICON_QUICK_PLAY = 5 };

extern u32 Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_IsUsableByEitherPlayer(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanUseFaceUpSlotById(int side, int slot, u16 id);
extern int Ov002_CanPlaySetSlotById(int side, int slot, int id);
extern int Ov002_HasPlayerStartedEffect(u16 id);

/* What the local player can do with a Spell or Trap on the field: activate it or nothing. On the other
 * player's side only the face-up cards that both players may use count. */
int Ov002_GetSpellTrapActionMask(u16 cardId, int player, int slot) {
    Ov002Slot *entry = &SLOT(player, slot);
    int actions = 0;

    if (Ov002_IsSlotProhibited(player, slot)) {
        if (player == DUEL_INFO.localPlayer) {
            DUEL.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        if (Card_IsMonster(cardId) == 0 && entry->faceUp && Card_IsUsableByEitherPlayer(cardId)) {
            Ov002Effect effect = {0};
            effect.id = cardId;
            effect.player = (u16)player;
            effect.swapPlayer = 1;
            effect.slot = (u16)slot;
            effect.event = 0;
            effect.category = 3;
            effect.copy = (u16)COPY(SLOT(player, slot).card);
            DUEL.actionBlockReason = 4;
            if (Ov002_CanUseFaceUpEffect(&effect, 0)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
        return actions;
    }
    if (entry->faceUp == 0) {
        switch (Card_GetType(cardId)) {
        case CARD_TYPE_SPELL: {
            int canActivateNow = 0;
            int phase;
            DUEL.actionBlockReason = 4;
            if (Card_GetIcon(cardId) == ICON_QUICK_PLAY) {
                canActivateNow = 1;
            }
            phase = DUEL.phase;
            if (phase == MAIN_PHASE_1 || phase == MAIN_PHASE_2) {
                if (DUEL.turnPlayer == DUEL_INFO.localPlayer) {
                    canActivateNow = 1;
                }
            }
            if (phase == STANDBY_PHASE && cardId == CURSE_OF_FIEND) {
                canActivateNow = 1;
            }
            if (canActivateNow) {
                if (Card_GetIcon(cardId) == ICON_EQUIP) {
                    DUEL.actionBlockReason = 10;
                }
                if (Ov002_CanPlaySetSlotById(player, slot, cardId)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
            } else if (phase == BATTLE_PHASE) {
                DUEL.actionBlockReason = 5;
            }
            break;
        }
        case CARD_TYPE_TRAP:
            DUEL.actionBlockReason = 4;
            if (Ov002_CanPlaySetSlotById(player, slot, cardId)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
            break;
        }
    } else {
        if (Ov002_HasPlayerStartedEffect(cardId)) {
            DUEL.actionBlockReason = 4;
            if (Ov002_CanUseFaceUpSlotById(player, slot, cardId)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
    }
    if (Card_IsMonster(cardId) == 0) {
        /* The effect is always kept on player 0 and holds for both. */
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE)) {
            actions &= ~(1 << ACTION_ACTIVATE);
        }
    }
    return actions;
}
