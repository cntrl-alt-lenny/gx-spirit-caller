typedef unsigned short u16;
typedef unsigned int u32;

extern int Card_GetType(u16 a);
extern int Card_GetIcon(u16 a);

typedef struct {
    u16 id;
    u16 pad : 12;
    u16 kind : 2;
    u16 rest : 2;
} Entry;

int func_ov002_02201bb0(u16 *a, Entry *b)
{
    if (b == 0) {
        return 0;
    }
    if (b->kind != 0) {
        return 0;
    }
    switch (*a) {
    case 0x134f:
        if (Card_GetType(b->id) == 0x16 && Card_GetIcon(b->id) == 2) {
            return 1;
        }
        return 0;
    case 0x1350:
        if (Card_GetType(b->id) == 0x16 && Card_GetIcon(b->id) == 4) {
            return 1;
        }
        return 0;
    case 0x1351:
        if (Card_GetType(b->id) == 0x17 && Card_GetIcon(b->id) == 4) {
            return 1;
        }
        return 0;
    }
    return 0;
}
