#include "../game/ov002_duel.h"

struct Self {
    unsigned short id;
    unsigned short player:1;
    unsigned short row:5;
    unsigned short pad:6;
    unsigned short kind:2;
    unsigned short pad2:2;
    unsigned short pad3:6;
    unsigned short field:9;
    unsigned short pad4:1;
};

extern int Ov002_RemoveSlotAndKeepEffects(void *self, int side, int index, int flags);
extern int Ov002_GetSlotController(int self, int idx, int mode);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
int Ov002_ResolveRemoveSelfKeepingEffects(struct Self *self) {
    if (self->kind == 1) {
        int player = self->player;
        int row = self->row;
        if (self->field != data_ov002_022cf08c.players[player & 1].slots[row].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[row].card.player) return 0;
        if (data_ov002_022cf08c.players[player & 1].slots[row].active == 0) return 0;
        if (Ov002_RemoveSlotAndKeepEffects(self, player, row, 0x2000) != 0) {
            int result = Ov002_GetSlotController(self->player, self->row, 1);
            unsigned short index = (self->field << 3) + (result << 2) + 1;
            Ov002_AddPlayerEffect(self->player, self->id, 0x21, index);
        }
    }
    return 0;
}
