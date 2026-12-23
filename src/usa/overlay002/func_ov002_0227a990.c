#include "../game/ov002_selection.h"

struct Entry { u16 id:13; u16 rest:3; u16 other; };
extern struct Entry data_ov002_022d0170[];
extern int func_ov002_021baf88(int id);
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
    if (func_ov002_021baf88(0x135d) != 0)
        data_ov002_022cd220.active = 1;
    if (d == 0) {
        data_ov002_022cd220.count = 0;
        data_ov002_022cd220.distinct = 0;
    }
    data_ov002_022cd220.index = b;
    data_ov002_022cd220.card = data_ov002_022d0170[b].id;
    data_ov002_022cd220.state = 1;
    data_ov002_022cd220.flags = 0;
    if (data_ov002_022cd220.count != 0)
        data_ov002_022cd220.flags |= 1;
    func_ov002_02254944(a);
    func_ov002_0227a80c();
}
