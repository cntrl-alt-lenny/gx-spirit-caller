#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Ov002_CountActiveCards(int id);
extern void func_ov002_02254944(int a);
extern void func_ov002_0227a80c(void);
void func_ov002_0227a990(int a, int b, int c, int d, int e)
{
    if (c < 0) return;
    data_ov002_022cd220.player = a;
    data_ov002_022cd220.slot = c;
    if (e != 0) {
        data_ov002_022cd220.active = 1;
        data_ov002_022cd220.mode = 0;
    } else {
        data_ov002_022cd220.active = 0;
        data_ov002_022cd220.mode = 1;
    }
    if (Ov002_CountActiveCards(0x135d) != 0)
        data_ov002_022cd220.active = 1;
    if (d == 0) {
        data_ov002_022cd220.count = 0;
        data_ov002_022cd220.distinct = 0;
    }
    data_ov002_022cd220.index = b;
    data_ov002_022cd220.card = data_ov002_022cf08c.records[b].id;
    data_ov002_022cd220.state = 1;
    data_ov002_022cd220.flags = 0;
    if (data_ov002_022cd220.count != 0)
        data_ov002_022cd220.flags |= 1;
    func_ov002_02254944(a);
    func_ov002_0227a80c();
}
