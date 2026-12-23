typedef unsigned int u32;
typedef unsigned short u16;

struct S { u16 a; u16 side : 1; u16 rest : 15; };
struct E { u32 id : 13; u32 rest : 19; };
struct Side {
    char pad0[0xc];
    u32 count;
    char pad1[0x120 - 0x10];
    struct E ids[1];
};

extern struct Side data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021bcf50(int a);
extern int func_0202e1e0(int a);
extern int func_0202e6a0(int a);

int func_ov002_022924d4(struct S *p)
{
    u32 i;
    u32 id;

    if (func_ov002_021ca1d8(p->side) == 0) {
        return 0;
    }
    if (func_ov002_021bcf50(p->side) == 0) {
        return 0;
    }
    i = 0;
    if (i < *(u32 *)(data_ov002_022cf098 + (p->side & 1) * 0x868)) {
        do {
            id = ((struct Side *)((char *)data_ov002_022cf08c + (p->side & 1) * 0x868))->ids[i].id;
            if (func_0202e1e0(id) != 0 && func_0202e6a0(id) != 0) {
                return 1;
            }
            i++;
        } while (i < ((struct Side *)((char *)data_ov002_022cf08c + (p->side & 1) * 0x868))->count);
    }
    return 0;
}
