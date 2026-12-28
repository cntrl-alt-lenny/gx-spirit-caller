#include "../game/ov002_effect_steps.h"

extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern void Ov002_SendHandCardAsCost(int player, int handIndex);

/* Cost: sends the player's other cards on the field, then the hand one card per call, to the
 * Grave. Nothing is paid when the event is EVENT_USE_SPELL_TRAP_TABLE. */
int Ov002_StartReversalQuiz(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        switch (EFFECTS.startState) {
        case 0: {
            int shift = effect->player << 4;
            Ov002_SendSlotsWithoutSourceId(
                    &effect->id, (1 << (shift + effect->slot)) ^ (0xffff << shift));
            EFFECTS.startState++;
            return 0;
        }
        case 1:
            if (DUEL.players[effect->player & 1].handCount != 0) {
                Ov002_SendHandCardAsCost(effect->player, 0);
                return 0;
            }
            EFFECTS.startState++;
            return 0;
        }
    }
    return 1;
}
