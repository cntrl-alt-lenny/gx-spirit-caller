typedef struct {
    unsigned short pad;
    unsigned short flag : 1;
} S;

typedef struct {
    unsigned int v;
    unsigned char pad[0x864];
} E;

extern unsigned int func_ov002_021c3afc(unsigned int a);
extern E data_ov002_022cf098[];

int func_ov002_022881ac(S *p)
{
    unsigned int n = func_ov002_021c3afc(p->flag);
    return data_ov002_022cf098[p->flag & 1].v <= n * 2;
}
