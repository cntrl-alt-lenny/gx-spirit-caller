#include "../game/ov002_effect_steps.h"

extern void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);

/* Apply both losses before either gain. Losses start with the opponent, gains with the source. */
int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int changes[2];
    int player;

    Ov002_ComputeEffectLifePointChanges(effect, changes);
    Ov002_BeginEventGroup();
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
    Ov002_EndEventGroup();
    return 0;
}
