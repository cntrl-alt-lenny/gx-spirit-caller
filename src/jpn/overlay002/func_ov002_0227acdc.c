#include "../game/ov002_selection.h"

struct Entry { u16 id:13; u16 rest:3; u16 other; };
extern struct Entry data_ov002_022d0170[];
extern int func_ov002_021b99c8(u32 a, u32 b);
extern void func_ov002_02254944(int a);
extern void func_ov002_0227a80c(void);
void func_ov002_0227acdc(int a, int b, int c, int d, int e)
{
    u32 id;
    if (c < 0) return;
    data_ov002_022cd220.player = a;
    data_ov002_022cd220.slot = c;
    data_ov002_022cd220.active = 1;
    data_ov002_022cd220.mode = d;
    if (e == 0) {
        data_ov002_022cd220.distinct = 0;
        data_ov002_022cd220.count = 0;
    }
    data_ov002_022cd220.index = b;
    data_ov002_022cd220.card = data_ov002_022d0170[b].id;
    data_ov002_022cd220.state = 4;
    id = data_ov002_022cd220.card;
    data_ov002_022cd220.savedCard = id;
    data_ov002_022cd220.flags = 4;
    data_ov002_022cd220.flags |= 1;
    if (id == 0x1578 || id == 0x1a92)
        data_ov002_022cd220.flags |= 0x10;
    if (func_ov002_021b99c8(a, b) >= 0)
        func_ov002_02254944(a);
    func_ov002_0227a80c();
}






