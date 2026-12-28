#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanActivateMonsterToGraveByBattle(Ov002Effect *effect, Ov002Effect *unusedContext);

/* The other player must hold a card. Without the face-down target mark that
 * Ov002_CommandAttackMonster puts on the player, BATTLE.revealedId must also be set. */
int Ov002_CanActivateBattleGraveWithEnemyHand(Ov002Effect *effect, Ov002Effect *context) {
    int player = effect->player;

    if (DUEL.players[(1 - player) & 1].handCount == 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, EFFECT_KEY_FACE_DOWN_TARGET) == 0) {
        if (BATTLE.revealedId == 0) {
            return 0;
        }
    }
    return Ov002_CanActivateMonsterToGraveByBattle(effect, context);
}
