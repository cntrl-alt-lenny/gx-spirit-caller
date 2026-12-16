struct Slot { unsigned id:13; unsigned flag:1; unsigned unused:8; unsigned category:8; unsigned rest:2; };
struct Context { char pad[0xc]; unsigned short value; };
struct State { char pad[0x48c]; struct Context *context; };
extern struct State data_ov002_022ce288;
extern char data_ov002_022cf16c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf180[];
extern int func_0202e234(int x);
extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8a8(int id);
extern int func_ov002_021ca5bc(int arg0);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224f178(int player, int unused, int idx) {
    int id;
    int value = data_ov002_022ce288.context->value;
    if (value == 0) {
        unsigned int offset = ((unsigned int)player & 1) * 0x868;
        unsigned int base = (unsigned int)data_ov002_022cf16c + offset;
        id = ((struct Slot *)(base + idx * 4 + 0x120))->id;
        unsigned int i;
        struct Slot *row;
        char *countbase;
        if (func_0202e234(id) == 0) return;
        if (func_0202b878(id) != 2) return;
        if ((int)func_0202b8a8(id) <= 1) return;
        countbase = data_ov002_022cf16c + offset;
        if (func_ov002_021ca5bc(((struct Slot *)(countbase + 0x120))[idx].category * 2 + ((struct Slot *)(countbase + 0x120))[idx].flag) == 0) return;
        id = func_0202b8a8(id);
        i = 0;
        if (*(unsigned int *)((char *)data_ov002_022cf180 + offset) > i) {
            row = (struct Slot *)(base + 0x418);
            do {
                int other = row->id;
                if (func_0202b878(other) == 2 && (int)func_0202b8a8(other) < id && func_ov002_021c33e4(player, player, i) != 0) {
                    func_ov002_02253458(player, 11, idx);
                    return;
                }
                i++;
                row++;
            } while (i < *(unsigned int *)(countbase + 0x14));
        }
    } else {
        int side = player & 1;
        unsigned int i = 0;
        if (data_ov002_022cf180[side].count > i) {
            struct Slot *row;
            char *base = data_ov002_022cf16c + side * 0x868;
            row = (struct Slot *)(base + 0x418);
            do {
                int id = row->id;
                if (func_0202e234(id) != 0 && func_0202b878(id) == 2 && (int)func_0202b8a8(id) < value && func_ov002_021c33e4(player, player, i) != 0) {
                    func_ov002_02253458(player, 14, i);
                }
                i++;
                row++;
            } while (i < *(unsigned int *)(base + 0x14));
        }
    }
}
