#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountMonsters(int player);
extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_HasAttackOption(int player, int slot, int mode);

/* Prepare the player's monsters for a new battle phase. If the opponent has two or more monsters,
 * each gets flag 25 and the opponent one effect 0x197d for it. If the opponent has any monster,
 * an active Ultimate Tyranno in attack position that can attack a monster or directly gets counter 1.
 * That test runs with the phase set to Battle. */
void Ov002_CommandResetAttacks(void) {
    int player;
    int i;
    Ov002Slot *slot;
    int other;
    int j;
    Ov002Player *field;
    char *cursor;
    int attackMask;
    int savedPhase;

    player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    field = &DUEL.players[player & 1];
    cursor = (char *)field;
    for (i = 0; i <= LAST_MONSTER_SLOT; i++, cursor += sizeof(Ov002Slot)) {
        CURSOR_SLOT(cursor).flags &= ~SLOT_ATTACK_USED;
        CURSOR_SLOT(cursor).flags &= ~SLOT_SECOND_ATTACK_USED;
        switch (Ov002_GetSlotCardId(player, i)) {
        case 0x186c:
        case ELEMENTAL_HERO_AVIAN:
        case 0x19c1:
        case CHIMERATECH_OVERDRAGON:
            Ov002_RemoveEffectsById(CURSOR_SLOT(cursor).chain,
                    (u16)Ov002_GetSlotCardId(player, i), 1);
            break;
        }
    }
    other = 1 - player;
    Ov002_RemoveEffectsById(SLOT(other, PLAYER_EFFECTS).chain, HELPOEMER, 1);
    if (Ov002_CountMonsters(other) >= 2) {
        slot = DUEL.players[other & 1].slots;
        for (j = 0; j <= LAST_MONSTER_SLOT; j++, slot++) {
            if (slot->card.id) {
                Ov002_WriteSlotFlag(other, j, 25, 1);
                Ov002_AppendSlotEffect(other, PLAYER_EFFECTS, 1, 0x197d, 0);
            }
        }
    }
    if (Ov002_CountMonsters(other) != 0) {
        savedPhase = DUEL.phase;
        DUEL.phase = BATTLE_PHASE;
        attackMask = 0;
        for (j = 0, cursor = (char *)field; j <= LAST_MONSTER_SLOT;
                j++, cursor += sizeof(Ov002Slot)) {
            if (Ov002_IsCardActiveAt(player, j, ULTIMATE_TYRANNO) != 0 &&
                    CURSOR_SLOT(cursor).battlePosition == 0) {
                if (Ov002_HasAttackOption(player, j, 1) != 0) {
                    attackMask |= 1 << j;
                }
            }
        }
        for (j = 0, cursor = (char *)field; j <= LAST_MONSTER_SLOT;
                j++, cursor += sizeof(Ov002Slot)) {
            if (attackMask & (1 << j)) {
                CURSOR_SLOT(cursor).counter = 1;
            }
        }
        DUEL.phase = savedPhase;
    }
    BATTLE.packed = 0;
    COMMAND_QUEUE.active = 0;
}
