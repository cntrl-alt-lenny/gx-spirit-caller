#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateWithRequiredFaceUpAlly(Ov002Effect *effect, Ov002Effect *context) {
    /* The default path keeps the incoming argument until a card ID replaces it. */
    int requiredId = (int)context;
    unsigned int event = effect->event;

    if (event == EVENT_USE_SPELL_TRAP_TABLE) {
        goto L_8c;
    }
    {
        int ip = effect->id;
        if (ip > 0x1765) {
            goto L_3c;
        }
        if (ip >= 0x1765) {
            goto L_64;
        }
        if (ip != 0x1760) {
            goto L_70;
        }
        requiredId = 0x1765 - 0x29;
        goto L_70;
L_3c:
        if (ip > BUBBLE_ILLUSION) {
            goto L_70;
        }
        if (ip < BURST_RETURN) {
            goto L_70;
        }
        if (ip == BURST_RETURN) {
            goto L_6c;
        }
        if (ip != BUBBLE_ILLUSION) {
            goto L_70;
        }
        requiredId = BUBBLE_ILLUSION - 0x91;
        goto L_70;
L_64:
        requiredId = 0x1765 - 0x29;
        goto L_70;
L_6c:
        requiredId = BUBBLE_ILLUSION - 0xe3;
L_70:
        if (Ov002_CountFaceUpCardsOf(effect->player, requiredId) == 0) {
            return 0;
        }
    }
L_8c:
    return 1;
}
