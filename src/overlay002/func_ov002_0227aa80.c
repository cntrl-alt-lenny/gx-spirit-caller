#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int Ov002_CountActiveCards(int id);
extern void func_ov002_02254a2c(int a);
extern void func_ov002_0227a8fc(void);
void func_ov002_0227aa80(int a, int b, int c, int d, int e)
{
    if (c < 0) return;
    data_ov002_022cd300.player = a;
    data_ov002_022cd300.slot = c;
    if (e != 0) {
        data_ov002_022cd300.active = 1;
        data_ov002_022cd300.mode = 0;
    } else {
        data_ov002_022cd300.active = 0;
        data_ov002_022cd300.mode = 1;
    }
    if (Ov002_CountActiveCards(0x135d) != 0)
        data_ov002_022cd300.active = 1;
    if (d == 0) {
        data_ov002_022cd300.count = 0;
        data_ov002_022cd300.distinct = 0;
    }
    data_ov002_022cd300.index = b;
    data_ov002_022cd300.card = data_ov002_022cf16c.records[b].id;
    data_ov002_022cd300.state = 1;
    data_ov002_022cd300.flags = 0;
    if (data_ov002_022cd300.count != 0)
        data_ov002_022cd300.flags |= 1;
    func_ov002_02254a2c(a);
    func_ov002_0227a8fc();
}
