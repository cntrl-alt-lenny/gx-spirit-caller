#include "../game/ov002_effect_steps.h"

extern void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);

/* Apply both losses before either gain. Losses start with the opponent, gains with the source. */
int Ov002_ResolveLifePointChanges(Ov002Effect *effect, int unusedPrevious) {
    int changes[2];
    int player;

    Ov002_ComputeEffectLifePointChanges(effect, changes);
    func_ov002_021e2a4c();
    player = 1 - effect->player;
    if (changes[player] < 0) {
        Ov002_DealEffectDamage(effect, player, -changes[player]);
    }
    player = effect->player;
    if (changes[player] < 0) {
        Ov002_DealEffectDamage(effect, player, -changes[player]);
    }
    player = effect->player;
    if (changes[player] > 0) {
        Ov002_QueueGainLifePoints(player, changes[player]);
    }
    player = 1 - effect->player;
    if (changes[player] > 0) {
        Ov002_QueueGainLifePoints(player, changes[player]);
    }
    func_ov002_021e2b6c();
    return 0;
}
