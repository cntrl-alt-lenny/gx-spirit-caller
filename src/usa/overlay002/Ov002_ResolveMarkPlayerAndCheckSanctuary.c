#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct {
    u16 f_0;
    u16 f_2;
} Self02210104;
struct Arg { u16 id; u16 side:1; u16 rest:15; u16 low:2; u16 blocked:1; u16 high:13; };

extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_ResolveLifePointChanges(Self02210104 *effect, int unused1);
int Ov002_ResolveMarkPlayerAndCheckSanctuary(struct Arg *self, int arg1) {
    Ov002_AddPlayerEffect(self->side, self->id, 1, 0);
    if (!self->blocked) {
        if (data_ov002_022cf08c.players[self->side & 1].slots[FIELD_SLOT].active == 0) return 0;
        if (data_ov002_022cf08c.players[self->side & 1].slots[FIELD_SLOT].card.id != 0x175e)
                return 0;
        return Ov002_ResolveLifePointChanges((Self02210104 *)self, arg1);
    }
    return 0;
}
