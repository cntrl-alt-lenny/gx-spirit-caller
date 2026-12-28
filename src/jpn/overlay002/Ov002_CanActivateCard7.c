#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

/* Returns 2, except 0 when two other face-up copies would make it draw but Protector of the
 * Sanctuary forbids that outside the draw phase. */
int Ov002_CanActivateCard7(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CountFaceUpCardsOfExcept(effect->player, effect->id, effect->slot) >= 2) {
        if (TURN.phase != DRAW_PHASE &&
                Ov002_CountActiveCardsOf(1 - effect->player, PROTECTOR_OF_THE_SANCTUARY, -1) != 0) {
            return 0;
        }
    }
    return 2;
}
