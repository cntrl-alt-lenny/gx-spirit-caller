#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateWithUnmarkedNamedDragon(Ov002Effect *effect) {
    int requiredId;

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        goto ret_one;
    }
    {
        unsigned short effectId = effect->id;
        switch (effectId) {
        case BURST_STREAM_OF_DESTRUCTION:
            requiredId = BLUE_EYES_WHITE_DRAGON_0FA7;
            break;
        case INFERNO_FIRE_BLAST:
            requiredId = RED_EYES_B_DRAGON;
            break;
        }
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, requiredId) == 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, requiredId) != 0) {
        return 0;
    }
ret_one:
    return 1;
}
