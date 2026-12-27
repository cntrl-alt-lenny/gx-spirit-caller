#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Self;
typedef struct { char pad[0x5a8]; int state; } State;
extern State data_ov002_022ce1a8;

extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_RemoveSlotsFromPlay(int a, int b, int c);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
int Ov002_ResolveSystemDown(Self *self) {
    int i, id;
    int state = data_ov002_022ce1a8.state;
    switch (state) {
    case 0x80:
        func_ov002_021e2a4c();
        Ov002_RemoveSlotsFromPlay((int)self, Ov002_GetFittingSlots(self), 0);
        return 0x7f;
    case 0x7f:
        if (Ov002_CanRemoveFromGrave(self->side, 1 - self->side)) {
            for (i = data_ov002_022cf08c.players[(1 - self->side) & 1].graveCount - 1; i >= 0; i--) {
                id = data_ov002_022cf08c.players[(1 - self->side) & 1].grave[i].id;
                if (Card_IsMonster(id) && Card_GetType(id) == 7) {
                    Ov002_QueueRemoveFromPlayByGraveCopy(1 - self->side, &data_ov002_022cf08c.players[(1 - self->side) & 1].grave[i], 1);
                    return 0x7f;
                }
            }
        }
        return 0x7e;
    case 0x7e:
        func_ov002_021e2b6c();
        break;
    }
    return 0;
}
