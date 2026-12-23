typedef unsigned short u16;

struct Obj6300 {
    u16 f0;
    u16 player : 1;
    u16 _pad : 15;
};

struct Data16c {
    char pad[0xcf8];
    int mode;
};

extern struct Data16c data_ov002_022d008c;

extern int func_ov002_022579d0(struct Obj6300 *obj, int p);
extern int func_ov002_02281650(struct Obj6300 *obj, int p, int arg);
extern int func_ov002_02259e8c(int player);
extern int func_ov002_02280870(int player);
extern int func_ov002_02285cc0(int player, int arg);

int func_ov002_022961f0(struct Obj6300 *obj)
{
    if (!func_ov002_022579d0(obj, 1 - obj->player)) {
        return 0;
    }
    if (data_ov002_022d008c.mode == 4) {
        return 1;
    }
    if (func_ov002_02281650(obj, 1 - obj->player, 0)) {
        return 1;
    }
    if (!func_ov002_02259e8c(obj->player)) {
        return 1;
    }
    if (func_ov002_02280870(obj->player) < 0) {
        return 1;
    }
    return func_ov002_02285cc0(obj->player, 0) == 0;
}
