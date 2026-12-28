#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateOnAttackOfFaceUpDefender(Ov002Effect *effect, Ov002Effect *context);
extern u32 Ov002_Random(u32 upperBound);
extern int Ov002_AskForCoinChoice(int text);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotDefense(int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int player, int amount);

/* A right call changes the position of the attacked monster. A wrong one deals the player
 * effect damage: the attacker's ATK less the DEF of the attacked monster, at least 0. */
int Ov002_ResolvePrepareToStrikeBack(Ov002Effect *effect, Ov002Effect *context) {
    int damage;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_CanActivateOnAttackOfFaceUpDefender(effect, context)) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            TURN.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(effect->player, effect->slot, 1, TURN.dialogResult);
        return 0x7e;
    case 0x7e:
        if (DUEL.replyValues[1]) {
            Ov002_TryChangePosition(effect, BATTLE.other, BATTLE.otherSlot, 0, 0);
        } else {
            damage = Ov002_GetSlotAttack(BATTLE.player, BATTLE.slot);
            damage -= Ov002_GetSlotDefense(BATTLE.other, BATTLE.otherSlot);
            if (damage <= 0) {
                damage = 0;
            }
            Ov002_DealEffectDamage(effect, effect->player, damage);
        }
        return 0;
    default:
        return 0;
    }
}
