#include "../game/ov002_summon.h"
#include "../game/ov002_list_actions.h"

int Ov002_CanActivateOnSummonWithListMinimum(Ov002Effect *self) {
    if (self->event == EVENT_NORMAL_SUMMON) {
        return (unsigned int)Ov002_CountListableCards(self->player, self->id, 0) >=
                self->detail.summon.distinct;
    }
    return 0;
}
