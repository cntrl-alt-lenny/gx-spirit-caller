#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

/* Bit n offers selected action n. Ov002_ChooseAttacker handles action 0, the attack, and
 * Ov002_DispatchSelectedAction the others. Actions 8 and 9 both change the battle position: 8 is
 * offered in defence position, 9 in attack position. */
enum { ATTACK_MASK = 1, FLIP_SUMMON_MASK = 0x20, TO_ATTACK_MASK = 0x100, TO_DEFENCE_MASK = 0x200 };

extern int Card_IsMonster(int id);
extern int Card_IsUsableByEitherPlayer(int cardId); /* May the other player use this card too? */
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_CanChangeBattlePosition(int player, int slot);
extern int Ov002_CanFlipSummon(int a, int b);
extern int Ov002_HasNoAttacksLeft(int player, int slot); /* Has it no attack left? */
extern int Ov002_HasAttackOption(int player, int slot, int mode); /* Has it a legal attack? */
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_HasPlayerStartedEffect(u16 id);

/* What the local player can do with a monster. On the other side of the field that is only the
 * effect of a card that both players may use. */
int Ov002_GetMonsterActionMask(u16 card, int player, int slot) {
    Ov002Slot *entry = &SLOT(player, slot);
    int actions = 0;

    if (slot > LAST_MONSTER_SLOT) {
        return actions;
    }
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        if (Card_IsMonster(card) && entry->faceUp && Card_IsUsableByEitherPlayer(card)) {
            Ov002Effect effect = {0};

            effect.id = card;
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
    switch (DUEL.phase) {
    case MAIN_PHASE_1:
    case MAIN_PHASE_2:
        if (Ov002_IsSlotProhibited(player, slot)) {
            if (player == DUEL_INFO.localPlayer) {
                DUEL.actionBlockReason = 0x10;
            }
        } else if (Ov002_CanChangeBattlePosition(player, slot)) {
            if (entry->faceUp) {
                if (entry->battlePosition) {
                    actions |= TO_ATTACK_MASK;
                } else {
                    actions |= TO_DEFENCE_MASK;
                }
            } else {
                if (!entry->battlePosition) {
                    actions |= TO_DEFENCE_MASK;
                }
                if (Ov002_CanFlipSummon(player, slot)) {
                    actions |= FLIP_SUMMON_MASK;
                }
            }
        }
        break;
    case BATTLE_PHASE:
        if (!Ov002_HasNoAttacksLeft(player, slot)) {
            DUEL.actionBlockReason = 7;
            if (Ov002_HasAttackOption(player, slot, 1)) {
                actions |= ATTACK_MASK;
            }
        } else {
            DUEL.actionBlockReason = 8;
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
        DUEL.actionBlockReason = 4;
        if (Ov002_CanUseFaceUpEffect(&effect, 0)) {
            actions |= 1 << ACTION_ACTIVATE;
        }
    }
    return actions;
}
