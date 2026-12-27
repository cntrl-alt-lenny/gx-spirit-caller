#include "../game/ov002_duel.h"

typedef struct {
 u16 id;
 u16 side:1; u16 slot:5; u16 rest:10;
 u16 pad4:2; u16 flag:1; u16 pad4a:3; u16 value:9; u16 pad4b:1;
} Obj;

extern void Ov002_RefreshProhibitionExceptions(int player, int slot);
int Ov002_ResolveProhibition(Obj *self) {
 if (self->flag) return 0;
 if (self->value != data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.index * 2 + data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.player) return 0;
 Ov002_RefreshProhibitionExceptions(self->side, self->slot);
 return 0;
}
