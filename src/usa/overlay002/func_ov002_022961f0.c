#include "../game/ov002_duel.h"

struct Obj6300 {
    u16 f0;
    u16 player : 1;
    u16 _pad : 15;
};

extern int Ov002_CountFittingSlotsOf(struct Obj6300 *obj, int p);
extern int func_ov002_02281650(struct Obj6300 *obj, int p, int arg);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int func_ov002_02280870(int player);
extern int func_ov002_02285cc0(int player, int arg);

int func_ov002_022961f0(struct Obj6300 *obj)
{
    if (!Ov002_CountFittingSlotsOf(obj, 1 - obj->player)) {
        return 0;
    }
    if (data_ov002_022cf08c.phase == 4) {
        return 1;
    }
    if (func_ov002_02281650(obj, 1 - obj->player, 0)) {
        return 1;
    }
    if (!Ov002_CanStillEnterBattlePhase(obj->player)) {
        return 1;
    }
    if (func_ov002_02280870(obj->player) < 0) {
        return 1;
    }
    return func_ov002_02285cc0(obj->player, 0) == 0;
}
