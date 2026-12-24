#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 player:1; u16 pad:15; u16 low:6; u16 key:9; u16 high:1; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3dc(int self, int idx);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02230bec(struct Obj *self) {
    int result, player, idx;
    switch (data_ov002_022ce1a8.state) {
    case 128:
        if (!Ov002_CountFreeMonsterZones(self->player)) return 0;
        if (!Ov002_CanSpecialSummon(self->player)) return 0;
        result = Ov002_ListCards(self->player, self->id, 0);
        if (!result) {
            func_ov002_021ae320(self->player, 13);
            return 120;
        }
        func_ov002_021e2a4c();
        data_ov002_022cf08c.dialogResult = 1;
        return 126;
    case 127:
        if (!Ov002_CountFreeMonsterZones(self->player) || !Ov002_ListCards(self->player, self->id, 0)) return 125;
        if (data_ov002_022cd664[self->player] == 1) data_ov002_022cf08c.dialogResult = 1;
        else func_ov002_021ae3dc(53, self->key);
        return 126;
    case 126:
        if (!data_ov002_022cf08c.dialogResult) return 125;
        player = self->player;
        idx = Ov002_FindInDeckById(player, self->id);
        func_ov002_0227acc8(player, &data_ov002_022cf08c.players[player & 1].deck[idx], 1, 0);
        return 127;
    case 125:
        Ov002_QueueDeckShuffle(self->player);
        func_ov002_021e2b6c();
        return 0;
    case 120:
        func_ov002_0226af64(1 - self->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
