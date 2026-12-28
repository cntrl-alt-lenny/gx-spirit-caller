#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct Self { u16 f0; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int phase; };
struct Context { int f0; int side; char pad[0x18]; int index; };
extern struct State gOv002_Chain;

extern struct Context gOv002_Battle;
extern int gOv002_PlayerTypes[];

extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
int Ov002_ChoosePyramidEnergy(struct Self *self) {
    switch (gOv002_Chain.phase) {
    case 0:
        if (gOv002_PlayerTypes[self->side] == 1) {
            int side = gOv002_Battle.side;
            if (side == self->side) {
                gOv002_Duel.dialogResult = 0;
            } else {
                gOv002_Duel.dialogResult = gOv002_Duel.players[side & 1].slots[gOv002_Battle.index].value;
            }
        } else {
            Ov002_AskFromFourOptions(0x7f, 0x198, 0x199, 0, 0, 15);
        }
        gOv002_Chain.phase++;
        return 0;
    case 1:
        Ov002_AppendEffectChoice((Ov002Effect *)self, (u16)(gOv002_Duel.dialogResult + 1));
        Ov002_RequestShowSelection(1 - self->side, self->f0, gOv002_Duel.dialogResult);
        return 1;
    }
    return 0;
}
