#include "../game/ov002_values.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "ov002_core.h"
#include "../game/ov002_card_search.h"

int Ov002_StartHEROFlash(Ov002Effect *self) {
    unsigned int i;

    if (self->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }

    Ov002_BeginEventGroup();

    for (i = 0; i < 4; i++) {
        int idx = Ov002_FindLastInGraveByName(self->player, gOv002_HEROFlashGraveCardIds[i]);
        if (idx < 0) {
            continue;
        }
        {
            char *ptr = (char *)&gOv002_Duel.players[self->player & 1].grave[idx];
            Ov002_QueueRemoveFromPlayByGraveCopy(self->player, ptr, 0);
        }
    }

    Ov002_EndEventGroup();
    return 1;
}
