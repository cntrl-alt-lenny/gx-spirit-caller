typedef struct {
    unsigned short pad0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 5;
    unsigned short kind : 6;
    unsigned short pad2 : 4;
} Entry;

typedef struct {
    char pad[0xcec];
    int a;
    int pad2[2];
    int b;
} Glob;

extern Glob data_ov002_022d008c;
extern int data_ov002_022cd314[];

int func_ov002_0228870c(Entry *p)
{
    if (data_ov002_022d008c.a == p->bit0) {
        return 0;
    }
    if ((unsigned short)(p->kind + 0xffee) <= 1) {
        return data_ov002_022cd314[2];
    }
    return data_ov002_022d008c.b == 5;
}
