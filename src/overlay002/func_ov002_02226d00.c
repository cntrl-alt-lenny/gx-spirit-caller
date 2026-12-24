#include "game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce288;

extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b094(int arg0, int arg1);
extern void func_ov002_0226b194(int arg0, int arg1, int arg2);
int func_ov002_02226d00(struct Self *self) {
    int player = data_ov002_022cf16c.turnPlayer ^ data_ov002_022ce288.count;
    int i;
    int opponent;
    switch (data_ov002_022ce288.state) {
    case 128:
        data_ov002_022ce288.count = 0;
        func_ov002_021e2b3c();
    case 127:
        if (Ov002_CanRemoveFromGrave(self->bit, 1-player) == 0) return 100;
        if (Ov002_ListCards(player, self->id, 0) == 0) return 100;
        func_ov002_0226b094(player, self->id);
        return 126;
    case 126:
        if (data_ov002_022cf16c.replyValues[0] == 0) return 100;
        func_ov002_0226b194(player, self->id, 3);
        return 125;
    case 125:
        i = 0;
        if (i < data_ov002_022cf16c.replyValues[0]) {
            opponent = 1-player;
            do {
                int index = Ov002_FindInGrave(opponent, data_ov002_022cf16c.replyValues[i + 1]);
                Ov002_QueueRemoveFromPlayByGraveCopy(opponent, &data_ov002_022cf16c.players[opponent & 1].grave[index], 1);
                i++;
            } while (i < data_ov002_022cf16c.replyValues[0]);
        }
        return 100;
    case 100:
        if (++data_ov002_022ce288.count < 2) return 127;
        func_ov002_021e2c5c();
        return 0;
    default:
        return 0;
    }
}
