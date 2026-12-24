#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 flag0:1;
    u16 field:5;
    u16 :10;
    u16 low:6;
    u16 value:9;
    u16 :1;
    u16 f6;
    u16 f8;
} Card021c1e44;
struct List { char pad[0x5d4]; unsigned int count; char pad2[4]; unsigned char types[1]; };
struct Item { unsigned int :9; unsigned int player:1; unsigned int index:4; unsigned int :2; unsigned int flag:1; unsigned int :15; };


extern struct List data_ov002_022ce1a8;
extern struct Item data_ov002_022ce7a4[];
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
int func_ov002_021ee72c(Card021c1e44 *self, int player, int idx) {
    unsigned int i;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    if (self->f0 == 0x1518) {
        if (Ov002_GetSlotAttack(player, idx) < 0x5dc) return 0;
    }
    if (self->f8 == 0) {


        int count = data_ov002_022ce1a8.count;
        for (i = 0; i < count; i++) {
            unsigned int type = data_ov002_022ce1a8.types[i];
            switch (type) {
            case 6: case 7: case 8:

                struct Item *item = &data_ov002_022ce7a4[i];
                if (player == item->player && idx == item->index) {
                    return self->flag0 != (item->flag ^ item->player);
                }
            }
        }
    } else {
        return Ov002_SlotHasEffectValue(player, idx, 0x1518, self->value);
    }
    return 0;
}
