typedef struct { unsigned int id : 13; unsigned int rest : 19; } Ent;
typedef struct { int pad[3]; unsigned int count; } Tbl;
extern Tbl data_ov002_022cdb98;
extern Ent data_ov002_022cdba8[];

extern int func_ov002_0227e65c(int a);
extern int func_ov002_02281884(int player, int id);
extern int Card_GetDeckLimit(int id);

int func_ov002_0227e77c(int arg)
{
    Ent *p;
    unsigned int i;
    unsigned int id;
    i = 0;
    if (i < data_ov002_022cdb98.count) {
        p = data_ov002_022cdba8;
        do {
            if (func_ov002_0227e65c(i) == 0) {
                id = p->id;
                if (func_ov002_02281884(arg, id) == 0) {
                    if (Card_GetDeckLimit(id) <= 1) return i;
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cdb98.count);
    }
    return -1;
}
