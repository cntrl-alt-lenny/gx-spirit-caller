#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int phase; };
struct Context { int f0; int side; char pad[0x18]; int index; };
extern struct State data_ov002_022ce1a8;

extern struct Context gOv002_Battle;
extern int data_ov002_022cd664[];

struct S0223dad0;
extern void Ov002_AppendEffectChoice(struct S0223dad0 *self, unsigned short val);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        int flags);
int Ov002_ChoosePyramidEnergy(struct Self *self) {
    switch (data_ov002_022ce1a8.phase) {
    case 0:
        if (data_ov002_022cd664[self->side] == 1) {
            int side = gOv002_Battle.side;
            if (side == self->side) {
                data_ov002_022cf08c.dialogResult = 0;
            } else {
                data_ov002_022cf08c.dialogResult = data_ov002_022cf08c.players[side & 1].slots[gOv002_Battle.index].value;
            }
        } else {
            Ov002_AskFromFourOptions(0x7f, 0x198, 0x199, 0, 0, 15);
        }
        data_ov002_022ce1a8.phase++;
        return 0;
    case 1:
        Ov002_AppendEffectChoice((struct S0223dad0 *)self, (u16)(data_ov002_022cf08c.dialogResult + 1));
        Ov002_RequestShowSelection(1 - self->side, self->f0, data_ov002_022cf08c.dialogResult);
        return 1;
    }
    return 0;
}
