#include "game/ov002_selection.h"

struct Entry { u16 id:13; u16 rest:3; u16 other; };
extern struct Entry data_ov002_022d0250[];
extern int func_ov002_021bb068(int id);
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
    if (func_ov002_021bb068(0x135d) != 0)
        data_ov002_022cd300.active = 1;
    if (d == 0) {
        data_ov002_022cd300.count = 0;
        data_ov002_022cd300.distinct = 0;
    }
    data_ov002_022cd300.index = b;
    data_ov002_022cd300.card = data_ov002_022d0250[b].id;
    data_ov002_022cd300.state = 1;
    data_ov002_022cd300.flags = 0;
    if (data_ov002_022cd300.count != 0)
        data_ov002_022cd300.flags |= 1;
    func_ov002_02254a2c(a);
    func_ov002_0227a8fc();
}
