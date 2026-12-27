#include "../game/ov002_duel.h"

struct Self022013d4 {
    unsigned short id;
    unsigned short b0:1;
    unsigned short rest:15;
    unsigned short :2;
    unsigned short blocked:1;
    unsigned short :13;
};
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_CanActivateWithAnyMonsterInHand(struct Self022013d4 *self, int arg1);
extern int Ov002_AskYesNo(int text);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
extern int func_ov002_0227da20(int id, int mode, int includeOptional);
int Ov002_ResolveTheCheerfulCoffin(struct Self022013d4 *self, int arg1) {
    int player = self->b0;
    unsigned i, count;
    if (self->blocked) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.count = 3;
        return 0x7d;
    case 0x7f:
        if (data_ov002_022ce1a8.count == 0) return 0;
        if (Ov002_CanActivateWithAnyMonsterInHand(self, arg1) == 0) return 0;
        if (data_ov002_022cd664[player] == 1) {
            data_ov002_022cf08c.dialogResult = 0;
            count = data_ov002_022cf08c.players[player & 1].handCount;
            for (i=0; i < count; i++) {
                if (func_ov002_0227da20(data_ov002_022cf08c.players[player & 1].hand[i].id, 0, 0))
                    data_ov002_022cf08c.dialogResult = 1;
                count = data_ov002_022cf08c.players[player & 1].handCount;
            }
        } else {
            Ov002_AskYesNo(0x28);
        }
        return 0x7e;
    case 0x7e:
        return data_ov002_022cf08c.dialogResult ? 0x7d : 0;
    case 0x7d:
        Ov002_RequestDiscard(player, 1, 1, 0);
        --data_ov002_022ce1a8.count;
        return 0x7f;
    }
    return 0;
}
