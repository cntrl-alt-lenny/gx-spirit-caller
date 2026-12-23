typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 id:13; u32 rest:19; } Entry;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern int func_ov002_021bd868(int, int);
extern int func_ov002_021c9ee4(int arg0);
extern int func_ov002_021bb82c(int player, int id);
extern int func_020317e4(int x);
extern int func_0202e3d8(int);
extern int func_ov002_021bbf20(int player, int (*fn)(int));
int func_ov002_021bdbb4(int a, int b)
{
    u32 off = (a & 1) * 0x868;
    u32 row = b * 0x14;
    if (*(u16 *)(data_ov002_022cf0c4 + off + row) != 0) return 0;
    if (func_ov002_021bd868(a,b) == 0) return 0;
    if (func_ov002_021c9ee4(a) == 0) return 0;
    { u32 id = ((Entry *)(data_ov002_022cf08c + off + 0x30 + row))->id;
    switch (id) {
    case 0x158b:
    case 0x160f:
        if (func_ov002_021bb82c(a, id) != 0) return 0;
        break;
    case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
        if (func_ov002_021bb82c(a, func_020317e4(id)) == 0) return 0;
        break;
    case 0x1691:
        if (func_ov002_021bbf20(a,func_0202e3d8) == 0) return 0;
        break;
    }
    }
    return 1;
}



