#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueSetDuelFlag(int bit, int val);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
/* Nonzero if the monster may attack directly with the opponent's field as it is. */
extern int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot);
/* Nonzero if an effect lets the monster attack directly. */
extern int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn);
extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);
extern void Ov002_RequestDamageStep(u32 markAttackUsed);

/* Ends the attack of target 0. Then target 1, another monster, attacks in its place if it still
 * can. */
int Ov002_ResolveDarkSpiritOfTheSilent(Ov002Effect *effect) {
    int player, slot, target, valid;
    Ov002Slot *slots;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (effect->effectNegated) return 0;
        if (DUEL.flags & 1) return 0;           /* a battle is being worked out */
        if (!((DUEL.flags >> 1) & 1)) return 0; /* no attack is declared */
        valid = 0;
        if (Ov002_IsTargetStillThere(effect, 1, 0)) {
            target = Ov002_GetTargetSlot(effect, 1);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            if (SLOT(player, slot).faceUp) valid = 1;
        }
        if (!valid) return 0;
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            target = Ov002_GetTargetSlot(effect, 0);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            if (SLOT(player, slot).faceUp && !Ov002_IsSlotUnaffectedByEffect(effect, player, slot)) {
                Ov002_QueueCommand(
                        (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_ATTACK_USED),
                        (u16)slot, 1, 0);
                Ov002_QueueSetDuelFlag(1, 0);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f: {
        int player, slot, target;

        /* The monster that was attacked must still be there. */
        if (BATTLE.otherSlot < MONSTER_SLOTS) {
            slots = DUEL.players[BATTLE.other & 1].slots;
            if (BATTLE.sides[1 - BATTLE.player].packed != COPY(slots[BATTLE.otherSlot].card)) {
                return 0;
            }
        }
        if (Ov002_IsTargetStillThere(effect, 1, 0)) {
            target = Ov002_GetTargetSlot(effect, 1);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            if (SLOT(player, slot).faceUp && !Ov002_IsSlotUnaffectedByEffect(effect, player, slot)) {
                if (SLOT(player, slot).battlePosition)
                    Ov002_TryChangePosition(effect, player, slot, 0, 0);
                return 0x7e;
            }
        }
        return 0;
    }
    case 0x7e:
        target = Ov002_GetTargetSlot(effect, 1);
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (!Ov002_PassesAttackRestrictions(player, slot, 0)) return 0;
        if (BATTLE.otherSlot >= MONSTER_SLOTS) {
            if (!Ov002_CanAttackDirectlyWithoutBlockers(player, slot) && !Ov002_GetDirectAttackEffectMode(player, slot, 1))
                return 0;
            Ov002_QueueCommand(
                    (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ATTACK_DIRECTLY),
                    (u16)slot, 1, 0);
        } else {
            if (!Ov002_CanAttackMonster(player, slot, BATTLE.other, BATTLE.otherSlot, 0))
                return 0;
            Ov002_QueueCommand(
                    (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ATTACK_MONSTER),
                    (u16)slot, (u16)BATTLE.otherSlot, (u16)BATTLE.other);
        }
        return 0x7d;
    case 0x7d:
        Ov002_RequestDamageStep(0);
        return 0;
    }
    return 0;
}
