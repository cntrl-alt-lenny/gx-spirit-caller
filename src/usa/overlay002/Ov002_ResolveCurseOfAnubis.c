#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

/* Both sides, the turn player's first. */
int Ov002_ResolveCurseOfAnubis(Ov002Effect *effect) {
    int player, slot, i;

    Ov002_BeginEventGroup();
    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov002_TryChangePosition(effect, player, slot, 0, 0);
                Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2, 0);
            }
        }
    }
    Ov002_EndEventGroup();
    return 0;
}
