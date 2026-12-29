#include "../game/ov002_effect.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_list_actions.h"

typedef unsigned short u16;
typedef int s32;

s32 Ov002_CanActivateMiracleDig(Ov002Effect *p) {
    if (Ov002_GoesToGraveByOwnerAndKind(p->player, 1) == 0) {
        return 0;
    }
    if (p->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountListableCards(p->player, p->id, 0) < 5) {
            return 0;
        }
    } else {
        if (Ov002_CountListableCards(p->player, p->id, 0) < 3) {
            return 0;
        }
    }
    return 1;
}
