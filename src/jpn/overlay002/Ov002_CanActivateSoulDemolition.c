#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"

/* Try each grave in turn. If neither yields a target, check the effect category. */
int Ov002_CanActivateSoulDemolition(Ov002Effect *self) {
    if (Ov002_CountFaceUpMonstersOfType(self->player, 3) != 0 &&
        gOv002_Duel.players[self->player & 1].lifePoints > 0x1f4) {
        if (Ov002_CanRemoveFromGrave(self->player, 1 - self->player) != 0) {
            if (Ov002_CountListableCards(self->player, self->id, 0) != 0) {
                return 2;
            }
        }
        if (Ov002_CanRemoveFromGrave(self->player, self->player) != 0) {
            if (Ov002_CountListableCards(1 - self->player, self->id, 0) != 0) {
                return 2;
            }
        }
    }
    return self->category == 0;
}
