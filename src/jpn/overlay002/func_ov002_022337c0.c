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

extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ResolveEffect(struct Self02257cfc *effect, int previous);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
int func_ov002_022337c0(Arg *self, int arg1)
{
    int copy = Ov002_GetTargetCopy((struct Node0223def4 *)self, 0);
    int index;
    int result;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (self->high6 != 0) {
            if (Ov002_FindInGrave(self->player, copy) >= 0) {
                (data_ov002_022ce1a8.state)++;
                return 1;
            }
        }
        return 0;
    case 1:
        self->f0 = data_ov002_022cf08c.records[copy].id;
        result = Ov002_ResolveEffect((struct Self02257cfc *)self, arg1);
        self->f0 = 0x1935;
        if (result != 0) return result;
        (data_ov002_022ce1a8.state)++;
        return 1;
    case 2:
        index = Ov002_FindInGrave(self->player, copy);
        if (index >= 0) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->player, &data_ov002_022cf08c.players[self->player & 1].grave[index], 0);
        }
        data_ov002_022ce1a8.state = 0;
        return 0;
    default:
        return 0;
    }
}
