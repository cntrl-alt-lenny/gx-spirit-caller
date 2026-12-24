#include "../game/ov002_duel.h"

struct Self { u16 id; u16 unused; u16 pad:6; u16 value:9; u16 tail:1; };
struct SelfDE04;
struct State { char pad[0x5b8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(void *self, int arg1, int arg2);
extern void func_ov002_0226b084(int arg0, int arg1, int arg2);
extern int Ov002_FindInGrave(int player, int id);
extern void func_ov002_0223dd14(struct SelfDE04 *self, int arg1, int arg2, int arg3);
int func_ov002_022417b8(struct Self *self) {
    int player = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.count;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        data_ov002_022ce1a8.count = 0;
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CanSpecialSummon(player) && Ov002_CountListableCards(player, self->id, self->value)) {
            func_ov002_0226b084(player, self->id, self->value);
            data_ov002_022ce1a8.state++;
        } else {
            data_ov002_022ce1a8.state += 2;
        }
        return 0;
    case 2: {
        int idx = Ov002_FindInGrave(player, data_ov002_022cf08c.replyValues[0]);
        Ov002CardWord *slots = data_ov002_022cf08c.players[player & 1].grave;
        func_ov002_0223dd14((struct SelfDE04 *)self, slots[idx].player, 0xe, slots[idx].index * 2 + slots[idx].player);
        data_ov002_022ce1a8.state++;
        return 0;
    }
    case 3:
        if (++data_ov002_022ce1a8.count >= 2) data_ov002_022ce1a8.state++;
        else data_ov002_022ce1a8.state = 1;
        return 0;
    default: return 1;
    }
}
