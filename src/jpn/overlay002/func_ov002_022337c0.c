#include "../game/ov002_duel.h"

struct Node0223def4;
struct Self02257cfc;
typedef struct {
    u16 f0;
    u16 player : 1;
    u16 rest2 : 15;
    u16 f4;
    u16 low6 : 8;
    u16 high6 : 8;
} Arg;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;

extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Ov002_FindInGrave(int player, int id);
extern int func_ov002_02257c14(struct Self02257cfc *self, int arg1);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
int func_ov002_022337c0(Arg *self, int arg1)
{
    int id = Ov002_GetTargetCopy((struct Node0223def4 *)self, 0);
    int index;
    int result;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (self->high6 != 0) {
            if (Ov002_FindInGrave(self->player, id) >= 0) {
                (data_ov002_022ce1a8.state)++;
                return 1;
            }
        }
        return 0;
    case 1:
        self->f0 = data_ov002_022cf08c.records[id].id;
        result = func_ov002_02257c14((struct Self02257cfc *)self, arg1);
        self->f0 = 0x1935;
        if (result != 0) return result;
        (data_ov002_022ce1a8.state)++;
        return 1;
    case 2:
        index = Ov002_FindInGrave(self->player, id);
        if (index >= 0) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->player, &data_ov002_022cf08c.players[self->player & 1].grave[index], 0);
        }
        data_ov002_022ce1a8.state = 0;
        return 0;
    default:
        return 0;
    }
}
